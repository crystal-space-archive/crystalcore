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

#ifndef __CC_BEHAVIOURLAYER__
#define __CC_BEHAVIOURLAYER__

// CS Includes
#include "csutil/strset.h"

// CEL Includes
#include "behaviourlayer/bl.h"

class CrystalCore;

/**
 * CEL requires a behaviour layer which will provide the entities with
 * the 'scripts' or behaviours. The behaviours basically control the game
 * logic. In some cases you can use real scripting languages for that (i.e.
 * python) and then you could use the standard CEL python behaviour layer.
 * In our case we want to use normal C++ classes to control the game logic
 * so we make our own behaviour layer which basically just creates the
 * required behaviour class depending on what the entity wants.
 */
class ccBehaviourLayer : public iCelBlLayer
{
private:
  CrystalCore* app;

  // This is a string set that is used to optimize message handling
  // for all behaviours. When a message from a property class arrives
  // to a behaviour this is a string. We map that string to an ID
  // in this stringset. Then we can use that ID to compare.
  csStringSet stringset;

public:
  // Constructor.
  ccBehaviourLayer (CrystalCore* app);
  // Destructor.
  virtual ~ccBehaviourLayer ();

  SCF_DECLARE_IBASE;

  virtual const char* GetName () const { return "bbCrystalCore"; }

  /**
   * We implement this function from iCelBlLayer so that we can create
   * our behaviour classes depending on the given behaviour name (script
   * name).
   */
  virtual iCelBehaviour* CreateBehaviour (iCelEntity* entity, const char* name);

  /**
   * Get the string set for behaviour messages.
   */
  csStringSet& GetStringSet () { return stringset; }
};

#endif

