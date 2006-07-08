/*
    Copyright (C) 2004-2006 by Jorrit Tyberghein
    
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
#include "csutil/syspath.h"
#include "csutil/databuf.h"
#include "cstool/collider.h"

#include "iutil/event.h"
#include "iutil/eventq.h"
#include "iutil/document.h"
#include "iutil/cmdline.h"
#include "iutil/csinput.h"
#include "iutil/plugin.h"
#include "iengine/engine.h"
#include "iengine/sector.h"
#include "iengine/region.h"
#include "iengine/camera.h"
#include "ivideo/fontserv.h"
#include "ivideo/graph3d.h"
#include "igraphic/imageio.h"
#include "ivaria/reporter.h"
#include "ivaria/stdrep.h"
#include "ivaria/collider.h"
#include "isndsys/ss_renderer.h"
#include "isndsys/ss_loader.h"
#include "imap/loader.h"

// CEL Includes
#include "celtool/initapp.h"
#include "celtool/stdparams.h"
#include "physicallayer/persist.h"
#include "physicallayer/propclas.h"
#include "propclass/defcam.h"
#include "propclass/mesh.h"
#include "propclass/input.h"
#include "propclass/linmove.h"
#include "propclass/actormove.h"
#include "propclass/zone.h"
#include "propclass/prop.h"
#include "propclass/timer.h"
#include "tools/entityloader.h"

// CC Includes
#include "application.h"
#include "behaviourlayer.h"
#include "levelloader.h"
#include "behaviours/be_base.h"
#include "behaviours/be_player.h"
#include "screens/screen.h"
#include "screens/startscreen.h"
#include "screens/gamescreen.h"
#include "screens/testscreen.h"

//------------------------------------------------------------------------

CrystalCore::CrystalCore () : csApplicationFramework(), levelloader (0),
  screenmanager (0)
{
  SetApplicationName ("crystalcore");
}

CrystalCore::~CrystalCore ()
{
  delete levelloader;
  delete screenmanager;
}

// Convenience function to get a csVector3 from a config file.
static csVector3 GetConfigVector (iConfigManager* config,
	const char* key, const char* def)
{
  csVector3 v;
  sscanf (config->GetStr (key, def), "%f,%f,%f", &v.x, &v.y, &v.z);
  return v;
}

bool CrystalCore::CreateGameManager ()
{
  gamemanager = pl->CreateEntity ("ent_gamemanager", bl, "cc_gamemanager",
	(const char*)0);
  if (!gamemanager) return false;
  return true;
}

bool CrystalCore::AddLevel (const char* leveldir, const char* levelfile,
    const char* entityname, const char* behaviour, int loadingmode)
{
  // Make 'leveldir' current vfs directory.
  if (!vfs->ChDirAuto (leveldir, 0, 0, levelfile))
    return false;

  // To start a level we basically create the level entity,
  // assign it the cc_level behaviour and then setup the pczonemanager
  // property class which will load the actual levels.
  csRef<iCelEntity> lev;
  lev = pl->CreateEntity (entityname, bl, behaviour,
  	"pczonemanager",	// Keep level data in this property class.
	(const char*)0);
  if (!lev) return false;

  levels.Push (lev);

  // Now get the iPcZoneManager interface so we can setup the level.
  csRef<iPcZoneManager> zonemgr = CEL_QUERY_PROPCLASS_ENT (lev,
  	iPcZoneManager);
  
  zonemgr->SetLoadingMode (loadingmode);

  // Create the levelloader to load our level.
  if (!levelloader->ParseLevel (levelfile, zonemgr))
    return false;

  return true;
}

void CrystalCore::Bind (iPcCommandInput* pcinput, const char* cfg,
    const char* def, const char* action, bool do_alt)
{
  csString event = app_cfg->GetStr (cfg, def);
  if (event.Length () == 0) return;
  pcinput->Bind (event, action);
  if (do_alt)
  {
    csString cfg_alt = cfg;
    cfg_alt += ".alt";
    Bind (pcinput, cfg_alt, 0, action, false);
  }
}

bool CrystalCore::CreatePlayer (const char* playername,
	const char* level_entityname)
{
  // Now we construct the first part of our config name which is based
  // on the playername.
  csString cfgkey = "CrystalCore.";
  cfgkey += playername;
  cfgkey += ".";

  // Create our player entity.
  player = pl->CreateEntity ("ent_player", bl,
  	app_cfg->GetStr (cfgkey+"Behaviour", "cc_player"),
	"pcdefaultcamera",	// The player has a camera.
	"pcmesh",		// This is the mesh for the player.
	"pclinearmovement",	// Movement system property class.
	"pcactormove",		// Actor movement control.
	"pccommandinput",	// Keyboard movement.
	"pcproperties",		// Attributes for player (health, ammo, ...).
	"pcinventory",		// The inventory.
	"pctimer",		// For mousemove.
  	(const char*)0);
  if (!player) return false;

  // Set some settings.
  ccBehaviourPlayer* bbplay = (ccBehaviourPlayer*)(player->GetBehaviour ());
  float max_pickuprange = app_cfg->GetFloat (cfgkey+"MaxPickupRange", 3.0f);
  float max_targetrange = app_cfg->GetFloat (cfgkey+"MaxTargetRange", 20.0f);
  float hor_factor = app_cfg->GetFloat (cfgkey+"HorizontalMouseFactor", 0.7f);
  float vert_factor = app_cfg->GetFloat (cfgkey+"VerticalMouseFactor", 0.6f);
  bool inverted = app_cfg->GetBool (cfgkey+"Inverted", false);
  bbplay->SetPlayerSettings (max_pickuprange, max_targetrange,
  	hor_factor, vert_factor, inverted);
  csString pickup_sound = app_cfg->GetStr (cfgkey+"PickupSound", "");
  csString drop_sound = app_cfg->GetStr (cfgkey+"DropSound", "");
  bbplay->SetSoundSettings (pickup_sound, drop_sound);

  // Set up player properties.
  csRef<iPcProperties> pcprop = CEL_QUERY_PROPCLASS_ENT (player, iPcProperties);
  pcprop->SetProperty ("cc_health", (long)100);
  pcprop->SetProperty ("cc_ammo", (long)25);

  // Get the iPcCamera interface so that we can set the camera.
  csRef<iPcDefaultCamera> pccamera = CEL_QUERY_PROPCLASS_ENT (
  	player, iPcDefaultCamera);
  // Get the zone manager from the level entity which should have been created
  // by now.
  iCelEntity* level = pl->FindEntity (level_entityname);
  if (level == 0)
  {
    return ReportError (
    	"Can't find level '%s' for creating the player!", level_entityname);
  }

  csRef<iPcZoneManager> pczonemgr = CEL_QUERY_PROPCLASS_ENT (level,
  	iPcZoneManager);
  pccamera->SetZoneManager (pczonemgr, true, levelloader->GetStartRegion (),
  	levelloader->GetStartName ());

  pccamera->SetMode (iPcDefaultCamera::firstperson);
  pccamera->SetSpringParameters (
  	app_cfg->GetFloat (cfgkey+"firstperson.SpringCoef", 10.0f),
  	app_cfg->GetFloat (cfgkey+"firstperson.DampeningCoef", 0.1f),
  	app_cfg->GetFloat (cfgkey+"firstperson.SpringLength", 0.01f));
  pccamera->SetPitch (app_cfg->GetFloat (cfgkey+"firstperson.Pitch", -0.4f));

  pccamera->SetMode (iPcDefaultCamera::thirdperson);
  pccamera->SetSpringParameters (
  	app_cfg->GetFloat (cfgkey+"thirdperson.SpringCoef", 3.5f),
  	app_cfg->GetFloat (cfgkey+"thirdperson.DampeningCoef", 0.25f),
  	app_cfg->GetFloat (cfgkey+"thirdperson.SpringLength", 0.01f));
  pccamera->SetPitch (app_cfg->GetFloat (cfgkey+"thirdperson.Pitch", -0.4f));

  pccamera->SetMode (iPcDefaultCamera::m64_thirdperson);
  pccamera->SetSpringParameters (
  	app_cfg->GetFloat (cfgkey+"m64_thirdperson.SpringCoef", 3.5f),
  	app_cfg->GetFloat (cfgkey+"m64_thirdperson.DampeningCoef", 0.25f),
  	app_cfg->GetFloat (cfgkey+"m64_thirdperson.SpringLength", 0.01f));
  pccamera->SetMinMaxCameraDistance (
  	app_cfg->GetFloat (cfgkey+"m64_thirdperson.MinDistance", 2.0f),
  	app_cfg->GetFloat (cfgkey+"m64_thirdperson.MaxDistance", 6.0f));
  pccamera->SetTurnSpeed (
  	app_cfg->GetFloat (cfgkey+"m64_thirdperson.TurnSpeed", 1.0f));
  pccamera->SetPitch (app_cfg->GetFloat (cfgkey+"m64_thirdperson.Pitch", -0.4f));

  pccamera->SetMode (iPcDefaultCamera::lara_thirdperson);
  pccamera->SetSpringParameters (
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.SpringCoef", 3.5f),
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.DampeningCoef", 0.25f),
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.SpringLength", 0.01f));
  pccamera->SetMinMaxCameraDistance (
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.MinDistance", 2.0f),
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.MaxDistance", 6.0f));
  pccamera->SetTurnSpeed (
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.TurnSpeed", 1.0f));
  pccamera->SetSwingCoef (
  	app_cfg->GetFloat (cfgkey+"lara_thirdperson.SwingCoef", 0.7f));
  pccamera->SetPitch (app_cfg->GetFloat (cfgkey+"lara_thirdperson.Pitch", -0.4f));

  pccamera->SetMode (iPcDefaultCamera::freelook);
  pccamera->SetSpringParameters (
  	app_cfg->GetFloat (cfgkey+"freelook.SpringCoef", 3.5f),
  	app_cfg->GetFloat (cfgkey+"freelook.DampeningCoef", 0.25f),
  	app_cfg->GetFloat (cfgkey+"freelook.SpringLength", 0.01f));
  pccamera->SetMinMaxCameraDistance (
  	app_cfg->GetFloat (cfgkey+"freelook.MinDistance", 2.0f),
  	app_cfg->GetFloat (cfgkey+"freelook.MaxDistance", 16.0f));
  pccamera->SetPitch (app_cfg->GetFloat (cfgkey+"freelook.Pitch", -0.4f));

  pccamera->SetFirstPersonOffset (
  	GetConfigVector (app_cfg, cfgkey+"FirstPersonOffset", "0,1,0"));
  pccamera->SetThirdPersonOffset (
  	GetConfigVector (app_cfg, cfgkey+"ThirdPersonOffset", "0,1,3"));

  pccamera->SetModeName (app_cfg->GetStr (cfgkey+"CameraMode", "thirdperson"));

  // Get the iPcMesh interface so we can load the right mesh
  // for our player.
  csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (player, iPcMesh);
  pcmesh->SetPath (app_cfg->GetStr (cfgkey+"ModelPath", 0));
  pcmesh->SetMesh (
	app_cfg->GetStr (cfgkey+"ModelName", "box"),
	app_cfg->GetStr (cfgkey+"ModelFile", "/cc/models/box"));
  if (!pcmesh->GetMesh ())
    return ReportError (
    	"Error loading model! You can download the models from:\n"
	"http://www.crystalspace3d.org/support/crystalcore/\n"
	"See instructions in README.TXT.");

  if (pczonemgr->PointMesh (player->GetName (), levelloader->GetStartRegion (),
  	levelloader->GetStartName ()))
    return ReportError ("Can't find region or start position in region!");

  // Get iPcLinearMovement so we can setup the movement system.
  csRef<iPcLinearMovement> pclinmove = CEL_QUERY_PROPCLASS_ENT (player,
  	iPcLinearMovement);
  pclinmove->InitCD (
  	GetConfigVector (app_cfg, cfgkey+"Body", "0.5,0.8,0.5"),
  	GetConfigVector (app_cfg, cfgkey+"Legs", "0.5,0.4,0.5"),
  	GetConfigVector (app_cfg, cfgkey+"Offset", "0,0,0"));

  // Get the iPcActorMove interface so that we can set movement speed.
  csRef<iPcActorMove> pcactormove =
    CEL_QUERY_PROPCLASS_ENT (player, iPcActorMove);
  pcactormove->SetMovementSpeed (app_cfg->GetFloat (cfgkey+"MoveSpeed", 2.0f));
  pcactormove->SetRunningSpeed (app_cfg->GetFloat (cfgkey+"RunSpeed", 5.0f));
  pcactormove->SetRotationSpeed (app_cfg->GetFloat (
    cfgkey+"RotationSpeed", 1.75f));
  pcactormove->SetJumpingVelocity (app_cfg->GetFloat (
    cfgkey+"JumpingVelocity", 6.31f));

  // Get iPcCommandInput so we can do key bindings. The behaviour layer
  // will interprete the commands so the actor can move.
  csRef<iPcCommandInput> pcinput = CEL_QUERY_PROPCLASS_ENT (player,
  	iPcCommandInput);
  // We read the key bindings from the standard app_cfg file.
  pcinput->ScreenCoordinates (false);
  Bind(pcinput, "CrystalCore.Keys.forward", "up", "forward");
  Bind(pcinput, "CrystalCore.Keys.backward", "down", "backward");
  Bind(pcinput, "CrystalCore.Keys.rotateleft", "left", "rotateleft");
  Bind(pcinput, "CrystalCore.Keys.rotateright", "right", "rotateright");
  Bind(pcinput, "CrystalCore.Keys.strafeleft", "a", "strafeleft");
  Bind(pcinput, "CrystalCore.Keys.straferight", "d", "straferight");
  Bind(pcinput, "CrystalCore.Keys.run", "shift", "run");
  Bind(pcinput, "CrystalCore.Keys.cammode", "m", "cammode");
  Bind(pcinput, "CrystalCore.Keys.jump", "space", "jump");
  Bind(pcinput, "CrystalCore.Keys.center", "x", "center");
  Bind(pcinput, "CrystalCore.Keys.lookup", "pgup", "lookup");
  Bind(pcinput, "CrystalCore.Keys.lookdown", "pgdn", "lookdown");
  Bind(pcinput, "CrystalCore.Keys.fire", "ctrl", "fire");

  Bind(pcinput, "CrystalCore.Keys.clip_no", "f1", "clip_no");
  Bind(pcinput, "CrystalCore.Keys.clip_1", "f2", "clip_1");
  Bind(pcinput, "CrystalCore.Keys.clip_2", "f3", "clip_2");
  Bind(pcinput, "CrystalCore.Keys.clip_3", "f4", "clip_3");
  Bind(pcinput, "CrystalCore.Keys.clip_4", "f5", "clip_4");

  Bind(pcinput, "CrystalCore.Keys.teleport", "t", "teleport");
  Bind(pcinput, "CrystalCore.Keys.pickup", ",", "pickup");

  Bind(pcinput, "CrystalCore.Keys.mousemove", "MouseAxis0", "mousemove");

  // We use a timer for mouse movement.
  csRef<iPcTimer> pctimer = CEL_QUERY_PROPCLASS_ENT (player, iPcTimer);
  pctimer->WakeUpFrame (CEL_EVENT_PRE);

  return true;
}

void CrystalCore::StopLevels ()
{
  if (player)
  {
    pl->RemoveEntity (player);
    player = 0;
  }
  size_t i = levels.Length ();
  while (i > 0)
  {
    i--;
    pl->RemoveEntity (levels[i]);
  }
  levels.Empty ();
}

bool CrystalCore::CreateEntityFromMap (const char* entityname, iSector* sector,
  	iKeyValuePair* kvp, iCelRegion* region)
{
  // Get the document node that will load our entity.
  iDocumentNode* ent_loader_node = levelloader->LoadEntityLoader (entityname);
  if (!ent_loader_node) return false;

  // Use it to create an entity.
  iCelEntity* entity = entityloader->Load (ent_loader_node);
  if (!entity) return false;

  // Associate this entity with the region so that it will be removed
  // later when the region is unloaded.
  region->AssociateEntity (entity);

  // Now get our CC specific behaviour interface so that we can further
  // initialize the entity through our behaviour.
  csRef<iCCBehaviour> ccbehaviour = SCF_QUERY_INTERFACE (
  	entity->GetBehaviour (), iCCBehaviour);
  // If the behaviour doesn't implement iCCBehaviour it is probably created
  // by another behaviour layer. We leave it alone then.
  if (ccbehaviour)
  {
    if (!ccbehaviour->InitEntity (sector, kvp))
      return false;
  }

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
        if (!CreateEntityFromMap (entityname, sector, kp, region))
	  return ReportError ("Error creating entity '%s' in sector '%s'!",
	  	entityname, sector->QueryObject ()->GetName ());
      }
    }
  }

  return true;
}

iMeshWrapper* CrystalCore::FindMouseTarget (csVector3& isect,
	float targetlimit)
{
  if (!player_camera)
    player_camera = CEL_QUERY_PROPCLASS_ENT (player, iPcCamera);
  csVector3 v;
  iCamera* camera = player_camera->GetCamera ();
  // Setup perspective vertex, invert mouse Y axis.
  csVector2 p (mouse_driver->GetLastX (), camera->GetShiftY() * 2
  	- mouse_driver->GetLastY ());
  
  v =  camera->InvPerspective (p, targetlimit);
  csVector3 end = camera->GetTransform ().This2Other (v);

  iSector* sector = camera->GetSector ();
  CS_ASSERT (sector != 0);
  csVector3 origin = camera->GetTransform ().GetO2TTranslation ();
  origin = origin + (end-origin) * 0.02;

  csSectorHitBeamResult result = sector->HitBeamPortals (origin, end);
  iMeshWrapper* sel = result.mesh;
  if (sel == 0)
  {
      isect = end;
  }
  else
  {
      isect = result.isect;
  }
  return sel;
}

iMeshWrapper* CrystalCore::TraceBeam (iSector* sector, const csVector3& start,
	const csVector3& end)
{
  //csIntersectingTriangle closest_tri;
    
  csSectorHitBeamResult result = sector->HitBeamPortals (start, end);
  //(void)csColliderHelper::TraceBeam (cdsys, sector,
	//start, end, true,
	//closest_tri, isect, &sel);
  return result.mesh;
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
#if 0
    utf32_char code = csKeyEventHelper::GetCookedCode (&ev);
    if (code == CSKEY_ESC)
    {
      // The user pressed escape. For now we will simply exit the
      // application. The proper way to quit a Crystal Space application
      // is by broadcasting a cscmdQuit event. That will cause the
      // main runloop to stop. To do that we get the event queue from
      // the object registry and then post the event.
      Exit ();
    }
#endif
  }
  return false;
}

bool CrystalCore::OnInitialize (int argc, char* argv[])
{
  // Make sure the commandline has -silent.
  csRef<iCommandLineParser> cmdline = CS_QUERY_REGISTRY (object_reg,
  	iCommandLineParser);
  cmdline->AddOption ("silent", "true");

  // Setup config manager sets up an application specific configuration
  // file. In that config file we can add various tweaks and other
  // options for the game.
  // @@@ /this is not good! Need to fix! Much better would be to mount a
  // virtual path at $* (application resource directory), and read the file
  // from that location.
  if (!csInitializer::SetupConfigManager (object_reg, "/this/crystalcore.cfg", 
      GetApplicationName ()))
    return ReportError ("Can't initialize configuration manager!");

  // RequestPlugins() will load all plugins we specify. We call
  // celInitializer::RequestPlugins() rather than
  // csInitializer::RequestPlugins() in order to ensure that SCF also scans the
  // CEL plugin directories (as well as the CS plugin directories).  In
  // addition it will also check if there are plugins that need to be loaded
  // from the config system (both the application config and CS or global
  // configs). In addition it also supports specifying plugins on the
  // commandline.
  if (!celInitializer::RequestPlugins (object_reg,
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
	CS_REQUEST_PLUGIN ("cel.persistence.classic", iCelPersistence),
	CS_REQUEST_PLUGIN ("cel.addons.celentity", iEntityLoader),
	CS_REQUEST_PLUGIN ("crystalspace.collisiondetection.opcode",
	  iCollideSystem),
	CS_REQUEST_PLUGIN("crystalspace.sndsys.element.loader",
	  iSndSysLoader),
	CS_REQUEST_PLUGIN("crystalspace.sndsys.renderer.software",
	  iSndSysRenderer),
	CS_REQUEST_END))
    return ReportError ("Can't initialize plugins!");

  csBaseEventHandler::Initialize(GetObjectRegistry());

  // Now we need to setup an event handler for our application.
  // Crystal Space is fully event-driven. Everything (except for this
  // initialization) happens in an event.
  if (!RegisterQueue (object_reg, csevAllEvents (object_reg)))
    return ReportError ("Can't setup event handler!");

  return true;
}

void CrystalCore::Exit ()
{
  csRef<iEventQueue> q = CS_QUERY_REGISTRY (object_reg, iEventQueue);
  q->GetEventOutlet ()->Broadcast (csevQuit (object_reg));
}

void CrystalCore::OnExit ()
{
}

bool CrystalCore::ProcessMounts ()
{
  csRef<iConfigIterator> it = app_cfg->Enumerate ("CrystalCore.Mount.");
  if (it)
    while (it->Next ())
    {
      const char* vp = it->GetKey (true);
      csString virtualpath = "/";
      virtualpath += vp;
      vfs->Mount (virtualpath, it->GetStr ());
    }

  return true;
}

bool CrystalCore::CheckMountVersions ()
{
  bool success = true;
  csRef<iConfigIterator> it = app_cfg->Enumerate ("CrystalCore.TestVersion.");
  if (it)
    while (it->Next ())
    {
      const char* vp = it->GetKey (true);
      csString virtualpath = "/vertest/";
      virtualpath += vp;
      virtualpath += "/version.txt";
      csRef<iDataBuffer> buf = vfs->ReadFile (virtualpath);
      int version = -1;
      if (buf) sscanf (buf->GetData (), "%d", &version);
      int desired_version;
      sscanf (it->GetStr (), "%d", &desired_version);
      if (desired_version != version)
      {
        success = false;
        ReportError (
	  "Version mismatch for '%s.zip': wanted %d but found %d!\n"
	  "Get the proper version from:\n"
	  "http://www.crystalspace3d.org/support/crystalcore/",
	  it->GetKey (true), desired_version, version);
      }
    }

  return success;
}

bool CrystalCore::ProcessPreLoads ()
{
  csRef<iConfigIterator> it = app_cfg->Enumerate ("CrystalCore.Preload.");
  if (it)
  {
    iRegion* preload_region = engine->CreateRegion ("cc_preloads");
    while (it->Next ())
    {
      csString key = it->GetKey (true);
      iBase* result;
      csString filename = it->GetStr ();
      key = "CrystalCore.PreloadPath."+key;
      const char* path = app_cfg->GetStr (key, 0);
      if (path)
      {
        vfs->PushDir (path);
      }
      if (!loader->Load (filename, result, preload_region, false, true))
      {
	return ReportError ("Error loading '%s'!", (const char*)filename);
      }
      if (path)
      {
        vfs->PopDir ();
      }
    }
    engine->PrecacheDraw (preload_region);
  }

  return true;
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

  engine = CS_QUERY_REGISTRY (object_reg, iEngine);
  if (!engine)
    return ReportError ("Can't find 3D engine!");

  loader = CS_QUERY_REGISTRY (object_reg, iLoader);
  if (!loader)
    return ReportError ("Can't find the map loader!");

  cdsys = CS_QUERY_REGISTRY (object_reg, iCollideSystem);
  if (!cdsys)
    return ReportError ("Can't find the collision detection system!");

  mouse_driver = CS_QUERY_REGISTRY (object_reg, iMouseDriver);
  if (!mouse_driver)
    return ReportError ("Can't find the mouse driver!");

  vfs = CS_QUERY_REGISTRY (object_reg, iVFS);
  if (!vfs)
    return ReportError ("Can't find the virtual file system!");

  pl = CS_QUERY_REGISTRY (object_reg, iCelPlLayer);
  if (!pl)
    return ReportError ("Can't find the CEL physical layer!");

  app_cfg = CS_QUERY_REGISTRY (object_reg, iConfigManager);
  if (!app_cfg)
    return ReportError ("Can't find the config manager!");

  entityloader = CS_QUERY_REGISTRY (object_reg, iEntityLoader);
  if (!entityloader)
    return ReportError ("Can't find the CEL entity loader!");

  // For CEL we also need to load all property class factories that
  // we will need in the game.
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.timer"))
    return ReportError ("Error loading pctimer factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.defaultcamera"))
    return ReportError ("Error loading pcdefaultcamera factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.mesh"))
    return ReportError ("Error loading pcmesh factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.solid"))
    return ReportError ("Error loading pcsolid factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.linmove"))
    return ReportError ("Error loading pclinmove factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.pccommandinput"))
    return ReportError ("Error loading pccommandinput factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.colldet"))
    return ReportError ("Error loading pccolldet factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.actormove"))
    return ReportError ("Error loading pcactormove factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.npcmove"))
    return ReportError ("Error loading pcnpcmove factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.zonemanager"))
    return ReportError ("Error loading pczonemanager factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.trigger"))
    return ReportError ("Error loading trigger factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.awswindow"))
    return ReportError ("Error loading awswindow factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.quest"))
    return ReportError ("Error loading quest factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.inventory"))
    return ReportError ("Error loading inventory factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.characteristics"))
    return ReportError ("Error loading characteristics factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.projectile"))
    return ReportError ("Error loading projectile factory!");
  if (!pl->LoadPropertyClassFactory ("cel.pcfactory.soundsource"))
    return ReportError ("Error loading soundsource factory!");

  // Here we create an instance of our own behaviour layer and register
  // that to the physical layer.
  bl.AttachNew (new ccBehaviourLayer (this));
  pl->RegisterBehaviourLayer (bl);
  object_reg->Register (bl, "iCelBlLayer");

  // Now create the XML behaviour layer as well.
  csRef<iPluginManager> plugin_mgr = CS_QUERY_REGISTRY (object_reg,
  	iPluginManager);
  csRef<iCelBlLayer> blxml = CS_LOAD_PLUGIN (plugin_mgr,
      "cel.behaviourlayer.xml", iCelBlLayer);
  if (!blxml)
    return ReportError ("Can't load XML behaviour layer!");
  object_reg->Register (blxml, "blxml");
  pl->RegisterBehaviourLayer (blxml);

  // Mount all VFS paths we need from crystalcore.cfg.
  if (!ProcessMounts ())
    return false;

  // Check if all zip files have the right version.
  if (!CheckMountVersions ())
    return false;

  // Preload all models.
  if (!ProcessPreLoads ())
    return false;

  // Here we create our class that is responsible for loading
  // levels and entities in Crystal Core.
  levelloader = new ccLevelLoader (this);

  // Create the game manager entity.
  if (!CreateGameManager ())
    return false;

  // The screen manager.
  screenmanager = new ccScreenManager ();
  ccStartScreen* start_screen = new ccStartScreen (this);
  screenmanager->RegisterScreen (start_screen);
  start_screen->DecRef ();
  ccGameScreen* game_screen = new ccGameScreen (this);
  screenmanager->RegisterScreen (game_screen);
  game_screen->DecRef ();
  ccTestScreen* test_screen = new ccTestScreen (this);
  screenmanager->RegisterScreen (test_screen);
  test_screen->DecRef ();

  // Activate the start menu.
  if (!screenmanager->ActivateScreen ("ccStartScreen"))
    return false;

  // This calls the default runloop. This will basically just keep
  // broadcasting process events to keep the game going.
  Run ();

  return true;
}

