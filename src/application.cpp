/*
    Copyright (C) 2004 by Jorrit Tyberghein
    
    This file is part of Crystal Core.

    Crystal Core is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    Crystal Core is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Crystal Core; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#include "crystalcore.h"

// CS Includes
#include "iutil/vfs.h"
#include "cstool/initapp.h"
#include "cstool/keyval.h"
#include "csutil/cmdhelp.h"
#include "csutil/event.h"
#include "csutil/cfgacc.h"
#include "csutil/csstring.h"
#include "csutil/scanstr.h"
#include "csutil/syspath.h"

#include "iutil/event.h"
#include "iutil/eventq.h"
#include "iutil/document.h"
#include "iutil/cmdline.h"
#include "iengine/engine.h"
#include "iengine/sector.h"
#include "iengine/region.h"
#include "ivideo/fontserv.h"
#include "ivideo/graph3d.h"
#include "igraphic/imageio.h"
#include "ivaria/reporter.h"
#include "ivaria/stdrep.h"
#include "ivaria/collider.h"
#include "isound/renderer.h"
#include "isound/loader.h"
#include "imap/loader.h"

// CEL Includes
#include "physicallayer/persist.h"
#include "physicallayer/propclas.h"
#include "propclass/camera.h"
#include "propclass/mesh.h"
#include "propclass/input.h"
#include "propclass/linmove.h"
#include "propclass/actormove.h"
#include "propclass/zone.h"

// CC Includes
#include "application.h"
#include "behaviourlayer.h"
#include "levelloader.h"

//------------------------------------------------------------------------

class celZoneCallback : public iCelZoneCallback
{
private:
  CrystalCore* cc;
  csRef<iEngine> engine;

public:
  celZoneCallback (CrystalCore* cc)
  {
    SCF_CONSTRUCT_IBASE (0);
    celZoneCallback::cc = cc;
    engine = CS_QUERY_REGISTRY ((iObjectRegistry*)*cc, iEngine);
  }
  virtual ~celZoneCallback ()
  {
    SCF_DESTRUCT_IBASE ();
  }

  SCF_DECLARE_IBASE;

  virtual void RegionLoaded (iCelRegion* region)
  {
    // @@@@@ We need some kind of error reporting!!!

    // Now we traverse all newly loaded sectors so that we can
    // create the requested entities in them.
    // Find our region (CreateRegion() will find the region if the region
    // already exists).
    const char* regname = region->GetName ();
    iRegion* reg = engine->CreateRegion (regname);
    int i;
    iSectorList* sl = engine->GetSectors ();
    for (i = 0 ; i < sl->GetCount () ; i++)
    {
      iSector* sector = sl->Get (i);
      // Only create entities if the sector is in the current region.
      if (reg->IsInRegion (sector->QueryObject ()))
        if (!cc->CreateEntitiesFromMap (sector, region))
          return;
    }
  }

  virtual void RegionUnloaded (iCelRegion* region)
  {
  }
};

SCF_IMPLEMENT_IBASE (celZoneCallback)
  SCF_IMPLEMENTS_INTERFACE (iCelZoneCallback)
SCF_IMPLEMENT_IBASE_END

//------------------------------------------------------------------------

CrystalCore::CrystalCore () : csApplicationFramework()
{
  SetApplicationName ("crystalcore");
}

CrystalCore::~CrystalCore ()
{
}

// Convenience function to get a csVector3 from a config file.
static csVector3 GetConfigVector (csConfigAccess& config,
	const char* key, const char* def)
{
  csVector3 v;
  sscanf (config->GetStr (key, def), "%f,%f,%f", &v.x, &v.y, &v.z);
  return v;
}

// Transform a path so that every \ or / is replaced with $/.
// If 'add_end' is true there will also be a $/ at the end if there
// is not already one there.
// The result of this function must be deleted with delete[].
static char* TransformPath (const char* path, bool add_end)
{
  // The length we allocate below is enough in all cases.
  char* npath = new char [strlen (path)*2+2+1];
  char* np = npath;
  bool lastispath = false;
  while (*path)
  {
    if (*path == '/' || *path=='\\')
    {
      *np++ = '$';
      *np++ = '/';
      lastispath = true;
    }
    else
    {
      *np++ = *path;
      lastispath = false;
    }
    path++;
  }
  if (add_end && !lastispath)
  {
    *np++ = '$';
    *np++ = '/';
  }
  *np++ = 0;
  return npath;
}

bool CrystalCore::SetVFSDirectory (const char* path)
{
  if (vfs->Exists (path))
  {
    if (!vfs->ChDir (path))
      return ReportError ("Couldn't open '%s'!", path);
    return true;
  }

  // First check if it is a zip file.
  int pathlen = strlen (path);
  bool is_zip = pathlen >= 5 && !strcmp (path+pathlen-4, ".zip");
  char* npath = TransformPath (path, !is_zip);
  bool rc = vfs->Mount ("/lev/cc", npath);
  delete[] npath;
  if (!rc)
    return ReportError ("Couldn't mount '%s'!", path);
  if (!vfs->ChDir ("/lev/cc"))
    return ReportError ("Couldn't open '%s'!", path);
  return true;
}

csPtr<iDocument> CrystalCore::LoadXML (const char* file)
{
  csRef<iDocumentSystem> docsys = CS_QUERY_REGISTRY (object_reg,
  	iDocumentSystem);
  csRef<iDocument> doc = docsys->CreateDocument ();
  // First read the file from vfs.
  csRef<iDataBuffer> buf = vfs->ReadFile (file);
  if (!buf)
  {
    ReportError ("Couldn't load XML file '%s'!", file);
    return 0;
  }
  // Then parse it.
  const char* error = doc->Parse (buf);
  if (error != 0)
  {
    ReportError ("XML parser error for file '%s': %s!", file, error);
    return 0;
  }
  return csPtr<iDocument> (doc);
}

bool CrystalCore::StartLevel (const char* leveldir)
{
  // Make 'leveldir' current vfs directory.
  if (!SetVFSDirectory (leveldir))
    return false;

  // Load 'level.xml' there.
  csRef<iDocument> leveldoc = LoadXML ("level.xml");
  if (!leveldoc)
    return false;
  csRef<iDocumentNode> levelnode = leveldoc->GetRoot ()->GetNode ("level");
  if (!levelnode)
    return ReportError ("level.xml in '%s' is not a valid level file!",
    	leveldir);

  // To start a level we basically create the level entity,
  // assign it the cc_level behaviour and then setup the pczonemanager
  // property class which will load the actual levels.
  level = pl->CreateEntity ("ent_level", bl, "cc_level",
  	"pczonemanager",	// Keep level data in this property class.
	0);
  if (!level) return false;

  // Now get the iPcZoneManager interface so we can setup the level.
  csRef<iPcZoneManager> zonemgr = CEL_QUERY_PROPCLASS_ENT (level,
  	iPcZoneManager);

  // Setup a callback so we can create entities from the loaded map
  // files. We cannot easily predict when the zone manager loads new
  // regions so we need to setup a callback so we can create entities
  // as soon as a new region is created by the zone manager.
  celZoneCallback* cb = new celZoneCallback (this);
  zonemgr->AddZoneCallback (cb);
  cb->DecRef ();

  // Create the levelloader to load our level.
  ccLevelLoader loader (this);
  if (!loader.ParseLevel (levelnode, zonemgr))
    return false;
  level_start_region = loader.GetStartRegion ();
  level_start_name = loader.GetStartName ();

  return true;
}

bool CrystalCore::CreatePlayer (const char* playername, const char* configname)
{
  // First we add our configuration file to the system.
  // After doing this we can get the values from that file.
  csConfigAccess config;
  config.AddConfig (object_reg, configname);

  // Now we construct the first part of our config name which is based
  // on the playername.
  csString cfgkey = "CrystalCore.";
  cfgkey += playername;
  cfgkey += ".";

  // Create our player entity.
  player = pl->CreateEntity ("ent_player", bl,
  	config->GetStr (cfgkey+"Behaviour", "cc_player"),
	"pccamera",		// The player has a camera.
	"pcmesh",		// This is the mesh for the player.
	"pclinearmovement",	// Movement system property class.
	"pcactormove",		// Actor movement control.
	"pckeyinput",		// Keyboard movement.
  	0);
  if (!player) return false;

  // Get the iPcCamera interface so that we can set the camera.
  csRef<iPcCamera> pccamera = CEL_QUERY_PROPCLASS_ENT (player, iPcCamera);
  // Get the zone manager from the level entity which should have been created
  // by now.
  csRef<iPcZoneManager> pczonemgr = CEL_QUERY_PROPCLASS_ENT (level,
  	iPcZoneManager);
  pccamera->SetZoneManager (pczonemgr, true, level_start_region,
  	level_start_name);

  pccamera->SetMode (iPcCamera::firstperson);
  pccamera->SetSpringParameters (
  	config->GetFloat (cfgkey+"firstperson.SpringCoef", 10.0f),
  	config->GetFloat (cfgkey+"firstperson.DampeningCoef", 0.1f),
  	config->GetFloat (cfgkey+"firstperson.SpringLength", 0.01f));

  pccamera->SetMode (iPcCamera::thirdperson);
  pccamera->SetSpringParameters (
  	config->GetFloat (cfgkey+"thirdperson.SpringCoef", 3.5f),
  	config->GetFloat (cfgkey+"thirdperson.DampeningCoef", 0.25f),
  	config->GetFloat (cfgkey+"thirdperson.SpringLength", 0.01f));

  pccamera->SetMode (iPcCamera::m64_thirdperson);
  pccamera->SetSpringParameters (
  	config->GetFloat (cfgkey+"m64_thirdperson.SpringCoef", 3.5f),
  	config->GetFloat (cfgkey+"m64_thirdperson.DampeningCoef", 0.25f),
  	config->GetFloat (cfgkey+"m64_thirdperson.SpringLength", 0.01f));
  pccamera->SetMinMaxCameraDistance (
  	config->GetFloat (cfgkey+"m64_thirdperson.MinDistance", 2.0f),
  	config->GetFloat (cfgkey+"m64_thirdperson.MaxDistance", 6.0f));
  pccamera->SetTurnSpeed (
  	config->GetFloat (cfgkey+"m64_thirdperson.TurnSpeed", 1.0f));

  pccamera->SetMode (iPcCamera::lara_thirdperson);
  pccamera->SetSpringParameters (
  	config->GetFloat (cfgkey+"lara_thirdperson.SpringCoef", 3.5f),
  	config->GetFloat (cfgkey+"lara_thirdperson.DampeningCoef", 0.25f),
  	config->GetFloat (cfgkey+"lara_thirdperson.SpringLength", 0.01f));
  pccamera->SetMinMaxCameraDistance (
  	config->GetFloat (cfgkey+"lara_thirdperson.MinDistance", 2.0f),
  	config->GetFloat (cfgkey+"lara_thirdperson.MaxDistance", 6.0f));
  pccamera->SetTurnSpeed (
  	config->GetFloat (cfgkey+"lara_thirdperson.TurnSpeed", 1.0f));
  pccamera->SetSwingCoef (
  	config->GetFloat (cfgkey+"lara_thirdperson.SwingCoef", 0.7f));

  pccamera->SetMode (iPcCamera::freelook);
  pccamera->SetSpringParameters (
  	config->GetFloat (cfgkey+"freelook.SpringCoef", 3.5f),
  	config->GetFloat (cfgkey+"freelook.DampeningCoef", 0.25f),
  	config->GetFloat (cfgkey+"freelook.SpringLength", 0.01f));
  pccamera->SetMinMaxCameraDistance (
  	config->GetFloat (cfgkey+"freelook.MinDistance", 2.0f),
  	config->GetFloat (cfgkey+"freelook.MaxDistance", 16.0f));

  pccamera->SetFirstPersonOffset (
  	GetConfigVector (config, cfgkey+"FirstPersonOffset", "0,1,0"));
  pccamera->SetThirdPersonOffset (
  	GetConfigVector (config, cfgkey+"ThirdPersonOffset", "0,1,3"));

  pccamera->SetModeName (config->GetStr (cfgkey+"CameraMode", "thirdperson"));

  // Get the iPcMesh interface so we can load the right mesh
  // for our player.
  csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (player, iPcMesh);
  pcmesh->SetMesh (
	config->GetStr (cfgkey+"ModelName", "box"),
	config->GetStr (cfgkey+"ModelFile", "/this/data/testlevel/box"));
  pczonemgr->PointMesh (pcmesh, level_start_region, level_start_name);

  // Get iPcLinearMovement so we can setup the movement system.
  csRef<iPcLinearMovement> pclinmove = CEL_QUERY_PROPCLASS_ENT (player,
  	iPcLinearMovement);
  pclinmove->InitCD (
  	GetConfigVector (config, cfgkey+"Body", "0.5,0.8,0.5"),
  	GetConfigVector (config, cfgkey+"Legs", "0.5,0.4,0.5"),
  	GetConfigVector (config, cfgkey+"Offset", "0,0,0"));

  // Get the iPcActorMove interface so that we can set movement speed.
  csRef<iPcActorMove> pcactormove =
    CEL_QUERY_PROPCLASS_ENT (player, iPcActorMove);
  pcactormove->SetMovementSpeed (config->GetFloat (cfgkey+"MoveSpeed", 2.0f));
  pcactormove->SetRunningSpeed (config->GetFloat (cfgkey+"RunSpeed", 5.0f));
  pcactormove->SetRotationSpeed (config->GetFloat (
    cfgkey+"RotationSpeed", 1.75f));
  pcactormove->SetJumpingVelocity (config->GetFloat (
    cfgkey+"JumpingVelocity", 6.31f));

  // Get iPcCommandInput so we can do key bindings. The behaviour layer
  // will interprete the commands so the actor can move.
  csRef<iPcCommandInput> pcinput = CEL_QUERY_PROPCLASS_ENT (player,
  	iPcCommandInput);
  // We read the key bindings from the standard config file.
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.forward", "up"), "forward");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.backward", "down"),
    "backward");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.rotateleft", "left"),
    "rotateleft");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.rotateright", "right"),
    "rotateright");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.strafeleft", "a"),
    "strafeleft");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.straferight", "d"),
    "straferight");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.run", "shift"), "run");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.cammode", "m"), "cammode");
  pcinput->Bind(app_cfg->GetStr("CrystalCore.Keys.jump", "space"), "jump");

  return true;
}

bool CrystalCore::CreateEntityFromMap (const char* entityname, iSector* sector,
  	const csVector3& pos, iCelRegion* region)
{
  // First we try to find the config file that belongs to this type of
  // entity.
  csString entityconfig = "CrystalCore.Entity.";
  entityconfig += entityname;
  csString entityconfigfile = app_cfg->GetStr (entityconfig, "");
  if (entityconfigfile.IsEmpty ())
    return ReportError ("Can't find config file for entity '%s'!",
    	entityname);

  // Then we add our configuration file to the system.
  // After doing this we can get the values from that file.
  csConfigAccess config;
  config.AddConfig (object_reg, entityconfigfile);

  // Now we construct the first part of our config name which is based
  // on the playername.
  csString cfgkey = "CrystalCore.Entity.";
  cfgkey += entityname;
  cfgkey += ".";

  // Create the entity.
  csRef<iCelEntity> entity = pl->CreateEntity ("ent_entity", bl,
  	config->GetStr (cfgkey+"Behaviour", "cc_base"),
	"pcmesh",		// This is the mesh for the entity.
	"pclinearmovement",	// Movement system property class.
  	0);
  if (!entity) return false;

  // Associate this entity with the region so that it will be removed
  // later when the region is unloaded.
  region->AssociateEntity (entity);

  // Get the iPcMesh interface so we can load the right mesh
  // for our entity.
  csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (entity, iPcMesh);
  pcmesh->SetMesh (
	config->GetStr (cfgkey+"ModelName", "box"),
	config->GetStr (cfgkey+"ModelFile", "/this/data/testlevel/box"));
  pcmesh->MoveMesh (sector, pos);

  // Get iPcLinearMovement so we can setup the movement system.
  csRef<iPcLinearMovement> pclinmove = CEL_QUERY_PROPCLASS_ENT (entity,
  	iPcLinearMovement);
  pclinmove->InitCD (
  	GetConfigVector (config, cfgkey+"Body", "0.5,0.8,0.5"),
  	GetConfigVector (config, cfgkey+"Legs", "0.5,0.4,0.5"),
  	GetConfigVector (config, cfgkey+"Offset", "0,0,0"));

  return true;
}

bool CrystalCore::CreateEntitiesFromMap (iSector* sector, iCelRegion* region)
{
  // We use the iObject system here to find all the key/value pairs
  // in this sector. That way we can find the entities to create.
  csRef<iObjectIterator> it = sector->QueryObject ()->GetIterator ();
  while (it->HasNext ())
  {
    csRef<iKeyValuePair> kp = SCF_QUERY_INTERFACE (it->Next (), iKeyValuePair);
    if (kp)
    {
      // We found a key/value pair. Check if it is the one we need.
      // @@@ In future consider using a string hash for this.
      if (!strcmp (kp->GetKey (), "CrystalCore.Entity"))
      {
	const char* entityname = kp->GetValue ("type");
	csVector3 pos;
	// csScanStr is a little bit more powerful then sscanf.
	csScanStr (kp->GetValue ("position"), "%f,%f,%f",
		&pos.x, &pos.y, &pos.z);
        if (!CreateEntityFromMap (entityname, sector, pos, region))
	  return ReportError ("Error creating entity '%s' in sector '%s'!",
	  	entityname, sector->QueryObject ()->GetName ());
      }
    }
  }

  return true;
}

void CrystalCore::ProcessFrame ()
{
  // We let the CEL entity system do this so there is nothing here.
}

void CrystalCore::FinishFrame ()
{
  // Just tell the 3D renderer that everything has been rendered.
  g3d->FinishDraw ();
  g3d->Print (0);
}

bool CrystalCore::OnKeyboard (iEvent &ev)
{
  // We got a keyboard event.
  if (csKeyEventHelper::GetEventType (&ev) == csKeyEventTypeDown)
  {
    // The user pressed a key (as opposed to releasing it).
    utf32_char code = csKeyEventHelper::GetCookedCode (&ev);
    if (code == CSKEY_ESC)
    {
      // The user pressed escape. For now we will simply exit the
      // application. The proper way to quit a Crystal Space application
      // is by broadcasting a cscmdQuit event. That will cause the
      // main runloop to stop. To do that we get the event queue from
      // the object registry and then post the event.
      csRef<iEventQueue> q = CS_QUERY_REGISTRY (object_reg, iEventQueue);
      q->GetEventOutlet ()->Broadcast (cscmdQuit);
    }
  }
  return false;
}

bool CrystalCore::OnInitialize (int argc, char* argv[])
{
  // Setup config manager sets up an application specific configuration
  // file. In that config file we can add various tweaks and other
  // options for the game.
  // @@@ /this is not good! Need to fix! Much better would be to mount a
  // virtual path at $* (application resource directory), and read the file
  // from that location.
  if (!csInitializer::SetupConfigManager (object_reg, "/this/crystalcore.cfg", 
      GetApplicationName ()))
    return ReportError ("Can't initialize configuration manager!");

  // Instruct SCF to also scan for CEL plugins.
  csPluginPaths cel_paths;
  csString cel_path = getenv("CEL");
  if (!cel_path.IsEmpty())
  {
    cel_paths.AddOnce(cel_path, false, "cel");
    cel_path << PATH_SEPARATOR << "lib";
    cel_paths.AddOnce(cel_path, false, "cel");
    cel_path << PATH_SEPARATOR << "cel";
    cel_paths.AddOnce(cel_path, false, "cel");
  }
#ifdef CEL_PLUGIN_DIR
  cel_paths.AddOnce(CEL_PLUGIN_DIR, false, "cel");
#endif
  scfInitialize(&cel_paths);

  // RequestPlugins() will load all plugins we specify. In addition
  // it will also check if there are plugins that need to be loaded
  // from the config system (both the application config and CS or
  // global configs). In addition it also supports specifying plugins
  // on the commandline.
  if (!csInitializer::RequestPlugins (object_reg,
  	CS_REQUEST_VFS,
	CS_REQUEST_OPENGL3D,
	CS_REQUEST_ENGINE,
	CS_REQUEST_FONTSERVER,
	CS_REQUEST_IMAGELOADER,
	CS_REQUEST_LEVELLOADER,
	CS_REQUEST_REPORTER,
	CS_REQUEST_REPORTERLISTENER,
	CS_REQUEST_PLUGIN ("crystalspace.documentsystem.xmlread",
		iDocumentSystem),
	CS_REQUEST_PLUGIN ("cel.physicallayer", iCelPlLayer),
	CS_REQUEST_PLUGIN ("cel.persistance.classic", iCelPersistance),
	CS_REQUEST_PLUGIN ("crystalspace.collisiondetection.opcode",
		iCollideSystem),
	CS_REQUEST_PLUGIN ("crystalspace.sound.render.software", iSoundRender),
	CS_REQUEST_PLUGIN ("crystalspace.sound.loader.multiplexer",
		iSoundLoader),
	CS_REQUEST_END))
    return ReportError ("Can't initialize plugins!");

  // Now we need to setup an event handler for our application.
  // Crystal Space is fully event-driven. Everything (except for this
  // initialization) happens in an event.
  if (!RegisterQueue (object_reg))
    return ReportError ("Can't setup event handler!");

  return true;
}

void CrystalCore::OnExit ()
{
}

bool CrystalCore::Application ()
{
  // Open the main system. This will open all the previously loaded plug-ins.
  // i.e. all windows will be opened.
  if (!OpenApplication (object_reg))
    return ReportError ("Error opening system!");

  // Now get the pointer to various modules we need. We fetch them
  // from the object registry. The RequestPlugins() call we did earlier
  // registered all loaded plugins with the object registry.
  g3d = CS_QUERY_REGISTRY (object_reg, iGraphics3D);
  if (!g3d)
    return ReportError ("Can't find 3D renderer!");

  loader = CS_QUERY_REGISTRY (object_reg, iLoader);
  if (!loader)
    return ReportError ("Can't find the map loader!");

  vfs = CS_QUERY_REGISTRY (object_reg, iVFS);
  if (!vfs)
    return ReportError ("Can't find the virtual file system!");

  pl = CS_QUERY_REGISTRY (object_reg, iCelPlLayer);
  if (!pl)
    return ReportError ("Can't find the CEL physical layer!");

  app_cfg = CS_QUERY_REGISTRY (object_reg, iConfigManager);
  if (!app_cfg)
    return ReportError ("Can't find the config manager!");

  // For CEL we also need to load all property class factories that
  // we will need in the game.
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.camera"))
    return ReportError ("Error loading pccamera factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.mesh"))
    return ReportError ("Error loading pcmesh factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.solid"))
    return ReportError ("Error loading pcsolid factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.linmove"))
    return ReportError ("Error loading pclinmove factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.pckeyinput"))
    return ReportError ("Error loading pckeyinput factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.colldet"))
    return ReportError ("Error loading pccolldet factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.actormove"))
    return ReportError ("Error loading pcactormove factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.zonemanager"))
    return ReportError ("Error loading pczonemanager factory!");

  // Here we create an instance of our own behaviour layer and register
  // that to the physical layer.
  bl.AttachNew (new ccBehaviourLayer (this));
  pl->RegisterBehaviourLayer (bl);

  // We also need to register it to the object registry.
  if (!object_reg->Register (bl, "iCelBlLayer"))
    return ReportError ("Can't register our behaviour layer!");

  // This is temporary. In the future we will start levels from within
  // a game menu. But we don't have a menu system yet.
  // First we check if there is a level file given on the commandline. If
  // yes then we use that. Otherwise we use the level file as given
  // in the 'CrystalCore.DefaultLevel' config. Note that the default level
  // is a directory in which we will try to find 'level.xml'.
  csRef<iCommandLineParser> cmdline = CS_QUERY_REGISTRY (object_reg,
  	iCommandLineParser);
  const char* level;
  if (!(level = cmdline->GetName ()))
    level = app_cfg->GetStr ("CrystalCore.DefaultLevel");
  if (!StartLevel (level))
    return ReportError ("Could not open level '%s'!", level);

  // Create our player.
  if (!CreatePlayer (
  	app_cfg->GetStr ("CrystalCore.Player.Name"),
	app_cfg->GetStr ("CrystalCore.Player.Config")))
    return ReportError ("Could not create our hero!");

  // This calls the default runloop. This will basically just keep
  // broadcasting process events to keep the game going.
  Run ();

  return true;
}
