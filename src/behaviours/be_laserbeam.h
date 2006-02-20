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

#ifndef __CC_BE_LASERBEAM__
#define __CC_BE_LASERBEAM__

// CS Includes
#include "csutil/weakref.h"

// CEL Includes
#include "celtool/stdparams.h"

// CC Includes
#include "be_weaponeffect.h"

class ccBehaviourLayer;
struct iPcMesh;
struct iPcTimer;
struct iVirtualClock;

// Speed of the laser in world units per second.
#define CC_LASERSPEED 60.0
// Maximum target distance of the laser.
#define CC_LASERTARGETDISTANCE 100.0

/**
 * This is the main behaviour for a laser beam.
 */
class ccBehaviourLaserBeam : public ccBehaviourWeaponEffect
{
private:
  // Here we remember all id's that we need for handling messages
  // in this behaviour.
  csStringID id_pctimer_wakeupframe;

  csWeakRef<iPcMesh> pcmesh;		// Weapon effect mesh.
  csWeakRef<iPcTimer> pctimer;
  csRef<iVirtualClock> vc;

  csWeakRef<iPcMesh> sourcemesh;	// Weapon source mesh.

  // Path for our beam to travel.
  csVector3 start, stop;
  // Total number of ticks to go from start to stop and number
  // of ticks still todo.
  csTicks ticks_total;
  int ticks_todo;

  // Damage parameters.
  celVariableParameterBlock* damage_params;

  // If true we are still firing (StopEffect() hasn't been called yet).
  bool firing;

  // Restart our laser.
  void RestartLaser ();

public:
  // Constructor.
  ccBehaviourLaserBeam (ccBehaviourLayer* bl, iCelEntity* entity);
  // Destructor.
  virtual ~ccBehaviourLaserBeam ();

  virtual const char* GetName () const { return "cc_laserbeam"; }
  virtual bool SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg);

  virtual bool InitEffect (iPcMesh* sourcemesh);
  virtual void StopEffect ();
};

#endif

