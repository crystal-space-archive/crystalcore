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
    along with Foobar; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#ifndef __CC_APPLICATION__
#define __CC_APPLICATION__

// CS Includes
#include "csutil/ref.h"

struct iObjectRegistry;
struct iEvent;
struct iGraphics3D;
struct iLoader;
struct iCelPlLayer;
struct iCelBlLayer;
struct iCelEntity;

/**
 * This is the main class of the Crystal Core project. It contains the
 * basic initialization code and the main event handler.
 */
class CrystalCore
{
private:
  /**
   * A pointer to the global object registry. This is very important to
   * get various modules and plugins from Crystal Space.
   */
  iObjectRegistry* object_reg;

  /**
   * A pointer to the 3D renderer plugin.
   */
  csRef<iGraphics3D> g3d;

  /**
   * A pointer to the map loader plugin.
   */
  csRef<iLoader> loader;

  /**
   * A pointer to the physical layer (CEL).
   */
  csRef<iCelPlLayer> pl;

  /**
   * A pointer to our own behaviour layer.
   */
  csRef<iCelBlLayer> bl;

  /**
   * The reference to our level entity. This is created by StartLevel().
   */
  csRef<iCelEntity> level;

  /**
   * Our event handler. This is a static function because we need to register
   * a function pointer to the event handler. This function will do nothing
   * more but call the real event handler in this class.
   */
  static bool CrystalCoreEventHandler (iEvent& ev);

  /**
   * This is the real event handler which is called by the static
   * CrystalCoreEventHandler() function.
   */
  bool HandleEvent (iEvent& ev);

  /**
   * Setup everything that needs to be rendered on screen. This routine
   * is called from the event handler in response to a cscmdProcess
   * broadcast message.
   */
  void SetupFrame ();

  /**
   * Finally render the screen. This routine is called from the event
   * handler in response to a cscmdFinalProcess broadcast message.
   */
  void FinishFrame ();

public:
  /**
   * Construct our game. This will do nothing yet, just store the object
   * registry.
   */
  CrystalCore (iObjectRegistry* object_reg);
  /**
   * Final destruction.
   */
  ~CrystalCore ();

  /**
   * Report an error.
   * This is a conveniance function specific to Crystal Core for reporting
   * errors. You can use printf style errors here.
   * This function always returns false. So you can do:
   *    return ReportError (...);
   */
  bool ReportError (const char* msg, ...);

  /**
   * Main initialization routine. This routine will set up everything that
   * is needed for Crystal Space and CEL (like load all needed plugins,
   * setup the event handler, ...).
   * In case of failure this routine will return false. You can assume
   * that the error message has been reported to the user.
   */
  bool Initialize ();

  /**
   * This routine fires up the main event loop. This is where everything
   * starts. This loop will basically start firing events which actually
   * causes Crystal Space to function. Only when the program exits this function
   * will return.
   */
  void Start ();

  /**
   * Start a level on the given vfs path. This function will load the
   * requested world file. The world file should contain the needed logic
   * to fire up the CEL entities.
   * This function returns false if there is a failure to load the level.
   * The error will be already reported.
   */
  bool StartLevel (const char* regionname, const char* vfspath);
};

#endif

