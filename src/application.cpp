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
#include "propclass/region.h"
#include "propclass/camera.h"
#include "propclass/mesh.h"
#include "propclass/input.h"
#include "propclass/linmove.h"
#include "propclass/actormove.h"

// CC Includes
#include "application.h"
#include "behaviourlayer.h"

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

bool CrystalCore::StartLevel (const char* regionname, const char* configname)
{
  // First we add our configuration file to the system.
  // After doing this we can get the values from that file.
  csConfigAccess config;
  config.AddConfig (object_reg, configname);

  // Now we construct the first part of our config name which is based
  // on the regionname.
  csString cfgkey = "CrystalCore.";
  cfgkey += regionname;
  cfgkey += ".";

  // To start a level we basically create the level entity,
  // assign it the cc_level behaviour and then setup the pcregion
  // property class which will load the actual map.
  level = pl->CreateEntity ("ent_level", bl,
  	config->GetStr (cfgkey+"Behaviour", "cc_level"),
  	"pcregion",	// Keep level data in this property class.
	0);
  if (!level) return false;

  // Now get the iPcRegion interface so we can set the file to load.
  csRef<iPcRegion> pcregion = CEL_QUERY_PROPCLASS_ENT (level, iPcRegion);
  csString vfspath = config->GetStr (cfgkey+"VFSPath");
  pcregion->SetWorldFile (vfspath, "world");
  pcregion->SetRegionName (regionname);
  if (!pcregion->Load ())
    return ReportError ("Couldn't load region '%s' at vfs path '%s'!",
    	regionname, (const char*)vfspath);

  // Now we traverse all newly loaded sectors so that we can
  // create the requested entities in them.
  csRef<iEngine> engine = CS_QUERY_REGISTRY (object_reg, iEngine);
  // Find our region (CreateRegion() will find the region if the region
  // already exists).
  iRegion* region = engine->CreateRegion (regionname);
  int i;
  iSectorList* sl = engine->GetSectors ();
  for (i = 0 ; i < sl->GetCount () ; i++)
  {
    iSector* sector = sl->Get (i);
    // Only create entities if the sector is in the current region.
    if (region->IsInRegion (sector->QueryObject ()))
      if (!CreateEntitiesFromMap (sector))
        return false;
  }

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
  // Get the region from the level entity which should have been created
  // by now.
  csRef<iPcRegion> pcregion = CEL_QUERY_PROPCLASS_ENT (level, iPcRegion);
  pccamera->SetRegion (pcregion);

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
  pcmesh->MoveMesh (pcregion->GetStartSector(), pcregion->GetStartPosition ());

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
  	const csVector3& pos)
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

bool CrystalCore::CreateEntitiesFromMap (iSector* sector)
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
        if (!CreateEntityFromMap (entityname, sector, pos))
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

//void CrystalCore::Start ()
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

  pl = CS_QUERY_REGISTRY (object_reg, iCelPlLayer);
  if (!pl)
    return ReportError ("Can't find the CEL physical layer!");

  app_cfg = CS_QUERY_REGISTRY (object_reg, iConfigManager);
  if (!app_cfg)
    return ReportError ("Can't find the config manager!");

  // For CEL we also need to load all property class factories that
  // we will need in the game.
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.region"))
    return ReportError ("Error loading pcregion! factory");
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

  // Here we create an instance of our own behaviour layer and register
  // that to the physical layer.
  bl.AttachNew (new ccBehaviourLayer (this));
  pl->RegisterBehaviourLayer (bl);

  // We also need to register it to the object registry.
  if (!object_reg->Register (bl, "iCelBlLayer"))
    return ReportError ("Can't register our behaviour layer!");

  // This is temporary. In the future we will start levels from within
  // a game menu. But we don't have a menu system yet.
  if (!StartLevel (
  	app_cfg->GetStr ("CrystalCore.Level.Name"),
	app_cfg->GetStr ("CrystalCore.Level.Config")))
    return ReportError ("Could not open level!");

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
