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

#ifndef __CC_APPLICATION__
#define __CC_APPLICATION__

// CS Includes
#include "csutil/ref.h"
#include "csutil/weakref.h"
#include "csutil/csbaseeventh.h"
#include "csutil/csstring.h"
#include "csutil/refarr.h"
#include "cstool/csapplicationframework.h"

#include "ivideo/graph3d.h"
#include "imap/loader.h"

// CEL Includes
#include "physicallayer/entity.h"
#include "physicallayer/pl.h"
#include "behaviourlayer/bl.h"
#include "propclass/zone.h"

struct iObjectRegistry;
struct iEvent;
struct iVFS;
struct iEngine;
struct iGraphics3D;
struct iCelPlLayer;
struct iCelBlLayer;
struct iCelEntity;
struct iCelRegion;
struct iEntityLoader;
struct iKeyValuePair;
struct iMouseDriver;
struct iCollideSystem;
struct iPcCamera;
struct iPcCommandInput;

class ccLevelLoader;
class ccScreenManager;

/**
 * This is the main class of the Crystal Core project. It contains the
 * basic initialization code and the main event handler.
 */
class CrystalCore : public csApplicationFramework,
		    public csBaseEventHandler
{
private:
  /**
   * A pointer to the 3D renderer plugin.
   */
  csRef<iGraphics3D> g3d;

  /**
   * A pointer to the 3D engine.
   */
  csRef<iEngine> engine;

  /**
   * A pointer to the map loader plugin.
   */
  csRef<iLoader> loader;

  /**
   * A pointer to vfs;
   */
  csRef<iVFS> vfs;

  /**
   * The mouse driver.
   */
  csRef<iMouseDriver> mouse_driver;

  /**
   * Collision detection.
   */
  csRef<iCollideSystem> cdsys;

  /**
   * The app config manager.
   */
  csRef<iConfigManager> app_cfg;

  /**
   * A pointer to the physical layer (CEL).
   */
  csRef<iCelPlLayer> pl;

  /**
   * A pointer to our own behaviour layer.
   */
  csRef<iCelBlLayer> bl;

  /**
   * The reference to our game manager entity. This entity is responsible
   * for switching between different states of the game.
   */
  csRef<iCelEntity> gamemanager;

  /**
   * An array of references to all levels we loaded. When the game
   * is active this will typically at least contain two levels: one for
   * the game and one for the hud system. In case of the start menu
   * only the menu level will be active. Use AddLevel() and StopLevels()
   * to control this.
   */
  csRefArray<iCelEntity> levels;

  /**
   * Our Crystal Core specific level loader class.
   */
  ccLevelLoader* levelloader;

  /**
   * Screen manager.
   */
  ccScreenManager* screenmanager;

  /**
   * The entity loader.
   */
  csRef<iEntityLoader> entityloader;

  /**
   * The reference to our player entity. This is created by CreatePlayer().
   */
  csRef<iCelEntity> player;

  /**
   * Also keep a reference to the camera property class in the player
   * entity.
   */
  csWeakRef<iPcCamera> player_camera;

  /**
   * Setup everything that needs to be rendered on screen. This routine
   * is called from the event handler in response to a cscmdProcess
   * broadcast message.
   */
  virtual void ProcessFrame ();

  /**
   * Finally render the screen. This routine is called from the event
   * handler in response to a cscmdFinalProcess broadcast message.
   */
  virtual void FinishFrame ();

  /**
   * Handle keyboard events - ie key presses and releases.
   * This routine is called from the event handler in response to a 
   * csevKeyboard event.
   */
  virtual bool OnKeyboard (iEvent &event);

  /**
   * Process all mounts in the application config. Returns false
   * on error (error already reported).
   */
  bool ProcessMounts ();

  /**
   * Check the version numbers of the data files.
   */
  bool CheckMountVersions ();

  /**
   * Process all models to preload in the application config. Returns false
   * on error (error already reported).
   */
  bool ProcessPreLoads ();

  /**
   * Do a bind and make sure lower/upper case chars are also bound to the
   * other case. Also support an '.alt' variant.
   */
  void Bind (iPcCommandInput* pcinput, const char* cfg, const char* def,
	const char* action, bool do_alt = true);

public:
  /**
   * Construct our game. This will do nothing yet, just set the application 
   * ID.
   */
  CrystalCore ();

  /**
   * Destructor.
   */
  virtual ~CrystalCore ();

  /**
   * Get the engine.
   */
  iEngine* GetEngine () const { return engine; }

  /**
   * Get the physical layer.
   */
  iCelPlLayer* GetPL () const { return pl; }

  /**
   * Get VFS.
   */
  iVFS* GetVFS () const { return vfs; }

  /**
   * Get application config.
   */
  iConfigManager* GetAppCfg () const { return app_cfg; }

  /**
   * Get the screen manager.
   */
  ccScreenManager* GetScreenManager () { return screenmanager; }

  /**
   * Exit the game.
   */
  void Exit ();
  
  /**
   * Final cleanup.
   */
  virtual void OnExit ();

  /**
   * Main initialization routine. This routine will set up some basic stuff
   * (like load all needed plugins, setup the event handler, ...).
   * In case of failure this routine will return false. You can assume
   * that the error message has been reported to the user.
   */
  virtual bool OnInitialize (int argc, char* argv[]);

  /**
   * Run the application.
   * First, there are some more initialization (everything that is needed 
   * by CrystalCore to use Crystal Space and CEL), Then this routine fires up 
   * the main event loop. This is where everything starts. This loop will 
   * basically start firing events which actually causes Crystal Space to 
   * function. Only when the program exits this function will return.
   */
  virtual bool Application ();

  /**
   * Add a level on the given vfs path. This function will load the
   * given level file it can find in the given directory. This level
   * descriptor file will describe the zones, regions, and maps that
   * are needed to fire a level.
   * This function returns false if there is a failure to load the level.
   * The error will be already reported.
   * This function will also find all entities in the world file and create
   * CEL entities for them. Entities in the world file are are indicated as
   * follows:
   *   <key name="CrystalCore.Entity" type="<type>" position="<x>,<y>,<z>" />
   * These are placed in a sector.
   * \param leveldir is the VFS path of the level.
   * \param levelfile is the name level file in that dir.
   * \param entityname name of the entity for this level.
   * \param behaviour is the name of the behaviour to use for the
   *        level entity.
   * \param the loading mode for the zone manager (CEL_ZONE_xxx).
   */
  bool AddLevel (const char* leveldir, const char* levelfile,
      const char* entityname, const char* behaviour,
      int loadingmode = CEL_ZONE_NORMAL);

  /**
   * Create the player entity.
   * The 'configname' is the name of the configuration file used to
   * setup this player.
   */
  bool CreatePlayer (const char* playername, const char* configname,
  	const char* level_entityname);

  /**
   * Stop a game: remove the player and all levels.
   */
  void StopLevels ();

  /**
   * Create the game manager entity.
   */
  bool CreateGameManager ();

  /**
   * Create a entity (usually called from within StartLevel()).
   */
  bool CreateEntityFromMap (const char* entityname, iSector* sector,
  	iKeyValuePair* kvp, iCelRegion* region);

  /**
   * StartLevel() calls this function for a sector to find all
   * entities in that sector. This will create all entities it
   * can find in that sector (using key-value pairs with key name
   * equal to 'CrystalCore.Entity'). Returns false on failure.
   */
  bool CreateEntitiesFromMap (iSector* sector, iCelRegion* region);

  /**
   * Find the mesh which we are currently targetting.
   * Returns the intersection point in 'isect'. Returns 0 if there is
   * no target within the given target limit (distance). If there is
   * no target then 'isect' will be set to the final point we can
   * reach along the given path.
   */
  iMeshWrapper* FindMouseTarget (csVector3& isect, float targetlimit);

  /**
   * Find the first mesh that we hit between start and end.
   */
  iMeshWrapper* TraceBeam (iSector* sector, const csVector3& start,
  	const csVector3& end);
};

#endif

