/*
    Copyright (C) 2005 by Jorrit Tyberghein
    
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

#ifndef __CC_SCREEN__
#define __CC_SCREEN__

// CS Includes
#include "csutil/ref.h"
#include "csutil/refcount.h"
#include "csutil/hash.h"

// CC Includes
#include "application.h"

class CrystalCore;

/**
 * This class represents a screen in Crystal Core.
 * Basically it manages everything that is needed for a specific screen state
 * of the application. Possible screens are: start menu, game,
 * setup screen, ...
 */
class ccScreen : public csRefCount
{
protected:
  CrystalCore* cc;

public:
  /**
   * Initialize.
   */
  ccScreen (CrystalCore* cc) : cc (cc) { }
  virtual ~ccScreen () { }

  /**
   * Return the name of this screen.
   */
  virtual const char* GetName () const = 0;

  /**
   * Activate this screen.
   */
  virtual bool Activate () = 0;

  /**
   * Deactivate this screen.
   */
  virtual void Deactivate () = 0;
};

/**
 * The screen manager.
 */
class ccScreenManager
{
private:
  csHash<csRef<ccScreen>, csString> screens;
  ccScreen* current_screen;

public:
  ccScreenManager () : current_screen (0) { }

  /**
   * Register a screen.
   */
  void RegisterScreen (ccScreen* screen);

  /**
   * Activate a screen. Returns false on failure.
   */
  bool ActivateScreen (const char* name);
};

#endif

