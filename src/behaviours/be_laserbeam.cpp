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
#include "csgeom/vector3.h"
#include "csgeom/vector3.h"
#include "csutil/scanstr.h"
#include "cstool/keyval.h"

#include "iengine/mesh.h"
#include "iengine/movable.h"

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/mesh.h"
#include "propclass/timer.h"

// CC Includes
#include "application.h"
#include "be_laserbeam.h"

ccBehaviourLaserBeam::ccBehaviourLaserBeam (ccBehaviourLayer* bl,
	iCelEntity* entity) : ccBehaviourWeaponEffect (bl, entity)
{
  iCelPropertyClass* pc = pl->CreatePropertyClass (entity, "pctimer");
  csRef<iPcTimer> pctimer = SCF_QUERY_INTERFACE (pc, iPcTimer);
  pctimer->WakeUp (500, false);
printf ("START TIMER entity=%p pc=%p!\n", entity, pc); fflush (stdout);

  id_pctimer_wakeup = pl->FetchStringID ("pctimer_wakeup");
}

ccBehaviourLaserBeam::~ccBehaviourLaserBeam ()
{
}

bool ccBehaviourLaserBeam::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  if (msg_id == id_pctimer_wakeup)
  {
    // Time to remove our effect.
printf ("FIRE TIMER!\n"); fflush (stdout);
    StopEffect ();
    return true;
  }
  return false;
}

bool ccBehaviourLaserBeam::InitEffect (iPcMesh* pcmesh)
{
  if (!ccBehaviourWeaponEffect::InitEffect (pcmesh))
    return false;
  printf ("Woosh!\n"); fflush (stdout);

  iMovable* movable = pcmesh->GetMesh ()->GetMovable ();
  csReversibleTransform mesh_transf = movable->GetFullTransform ();

  // Get the start position for our weapon. Currently we use the location
  // of the actor mesh for this. In future we must correct this to use the
  // location of the weapon. @@@
  csVector3 start = mesh_transf.GetOrigin ();

  // Calculate the forward vector in world space. In mesh local space this
  // vector is equal to 0,0,1. By using the mesh transform we can
  // transform that vector to world space.
  csVector3 forward = mesh_transf.This2OtherRelative (csVector3 (0, 0, 1));

  // Now we trace a beam from along this path to see how far our laser
  // can go.
  // @@@ TODO...

  return true;
}

void ccBehaviourLaserBeam::StopEffect ()
{
  ccBehaviourWeaponEffect::StopEffect ();
  printf ("BANG!\n"); fflush (stdout);
  pl->RemoveEntity (entity);
}

