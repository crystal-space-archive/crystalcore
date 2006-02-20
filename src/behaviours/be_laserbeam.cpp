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
#include "csqsqrt.h"

#include "iengine/mesh.h"
#include "iengine/movable.h"
#include "iengine/sector.h"
#include "iutil/virtclk.h"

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
  iCelPropertyClass* pc;
  
  pc = pl->CreatePropertyClass (entity, "pctimer");
  pctimer = SCF_QUERY_INTERFACE (pc, iPcTimer);

  pc = pl->CreatePropertyClass (entity, "pcmesh");
  pcmesh = SCF_QUERY_INTERFACE (pc, iPcMesh);
  pcmesh->SetMesh ("bluelaser", "/cc/entities/bluelaser_fact.xml");

  id_pctimer_wakeupframe = pl->FetchStringID ("pctimer_wakeupframe");

  vc = CS_QUERY_REGISTRY (object_reg, iVirtualClock);

  firing = false;

  damage_params = new celVariableParameterBlock ();
  damage_params->SetParameterDef (0, pl->FetchStringID (
		  	"cel.parameter.amount"), "amount");
  damage_params->SetParameterDef (1, pl->FetchStringID (
		  	"cel.parameter.source"), "source");
  damage_params->SetParameterDef (2, pl->FetchStringID (
		  	"cel.parameter.sector"), "sector");
  damage_params->SetParameterDef (3, pl->FetchStringID (
		  	"cel.parameter.position"), "position");
  damage_params->SetParameterDef (4, pl->FetchStringID (
		  	"cel.parameter.type"), "type");
}

ccBehaviourLaserBeam::~ccBehaviourLaserBeam ()
{
  delete damage_params;
}

bool ccBehaviourLaserBeam::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  if (msg_id == id_pctimer_wakeupframe)
  {
    csTicks elapsed = vc->GetElapsedTicks ();
    ticks_todo -= elapsed;
    if (ticks_todo <= 0)
    {
      // Time to remove our effect.
      if (firing)
        RestartLaser ();
      else
        pl->RemoveEntity (entity);
    }
    else
    {
      float r = float (ticks_total-ticks_todo) / float (ticks_total);
      csVector3 newpos = start + r * (stop-start);
      csVector3 current = pcmesh->GetMesh ()->GetMovable ()
      	->GetTransform ().GetOrigin ();

      // First test if we don't hit anything.
      sourcemesh->GetMesh ()->GetFlags ().Set (CS_ENTITY_NOHITBEAM);
      iSector* sector = pcmesh->GetMesh ()->GetMovable ()->GetSectors ()
      	->Get (0);
      iMeshWrapper* mesh = bl->GetApplication ()->TraceBeam (sector,
	current, newpos);
      if (mesh)
      {
        ticks_todo = 0;
	iCelEntity* hit_entity = pl->FindAttachedEntity (
	    mesh->QueryObject ());
	if (hit_entity)
	{
	  iCelBehaviour* hit_behave = hit_entity->GetBehaviour ();
	  if (hit_behave)
	  {
	    celData ret;
	    //@@@ TODO
	    damage_params->GetParameter (0).Set ((int32)2);
	    damage_params->GetParameter (1).Set (entity->GetName ());
	    damage_params->GetParameter (2).Set (
	    	sector->QueryObject ()->GetName ());
	    damage_params->GetParameter (3).Set (start);
	    //@@@ TODO
	    damage_params->GetParameter (4).Set ("cc_damage_energy");
	    hit_behave->SendMessage ("cc_damage", 0, ret, damage_params);
	  }
	}
      }
      sourcemesh->GetMesh ()->GetFlags ().Reset (CS_ENTITY_NOHITBEAM);

      pcmesh->MoveMesh (0, newpos);
    }
    return true;
  }
  return false;
}

void ccBehaviourLaserBeam::RestartLaser ()
{
  iMovable* movable = sourcemesh->GetMesh ()->GetMovable ();
  csReversibleTransform mesh_transf = movable->GetFullTransform ();

  // Get the start position for our effect from the source mesh.
  start = mesh_transf.GetOrigin ();

  // Find our target.
  csVector3 target;
  (void)bl->GetApplication ()->FindMouseTarget (target, CC_LASERTARGETDISTANCE);

  // @@@ Temporary correction because we are actually starting at the
  // actor mesh and not the weapon. This means that we are shooting
  // from the feet :-)
  start.y += .5;

  // Set the mesh at the correct position.
  pcmesh->MoveMesh (movable->GetSectors ()->Get (0), start);

  // Orient the beam in the correct direction (according to target).
  pcmesh->GetMesh ()->GetMovable ()->GetTransform ().LookAt (target-start,
  	csVector3 (0, 1, 0));

  // Our laser can go up to CC_LASERTARGETDISTANCE units so we let it go
  // that far.
  stop = start + CC_LASERTARGETDISTANCE * (target-start).Unit ();

  // Calculate the distance between start and stop and from that calculate
  // how long the beam will need to move.
  float dist = CC_LASERTARGETDISTANCE;
  ticks_total = csTicks (1000.0 * (dist / CC_LASERSPEED));
  ticks_todo = ticks_total;
}

bool ccBehaviourLaserBeam::InitEffect (iPcMesh* sourcemesh)
{
  if (!ccBehaviourWeaponEffect::InitEffect (sourcemesh))
    return false;

  ccBehaviourLaserBeam::sourcemesh = sourcemesh;
  pctimer->WakeUpFrame (CEL_EVENT_PRE);
  RestartLaser ();

  firing = true;
  return true;
}

void ccBehaviourLaserBeam::StopEffect ()
{
  ccBehaviourWeaponEffect::StopEffect ();
  // Setting firing to false will cause the effect to stop as soon
  // as the currently moving laser hits.
  firing = false;
}

