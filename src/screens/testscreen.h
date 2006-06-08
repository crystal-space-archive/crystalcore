/*
    Copyright (C) 2006 by Jorrit Tyberghein
    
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

#ifndef __CC_TESTSCREEN__
#define __CC_TESTSCREEN__

// CS Includes
#include "csutil/ref.h"

// CC Includes
#include "screen.h"

/**
 * The game menu screen.
 */
class ccTestScreen : public ccScreen
{
public:
  /**
   * Initialize.
   */
  ccTestScreen (CrystalCore* cc) : ccScreen (cc) { }
  virtual ~ccTestScreen () { }

  virtual const char* GetName () const { return "ccTestScreen"; }
  virtual bool Activate ();
  virtual void Deactivate ();
};

#endif

