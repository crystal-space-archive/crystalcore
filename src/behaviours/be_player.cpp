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
#include "csutil/scfstr.h"
#include "csutil/scfstringarray.h"
#include "cstool/collider.h"

#include "iutil/csinput.h"
#include "iengine/mesh.h"
#include "iengine/camera.h"
#include "imesh/object.h"
#include "imesh/spritecal3d.h"
#include "ivaria/collider.h"

// CEL Includes
#include "physicallayer/pl.h"
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/actormove.h"
#include "propclass/camera.h"
#include "propclass/zone.h"
#include "propclass/mesh.h"

// CC Includes
#include "application.h"
#include "be_player.h"
#include "be_weaponeffect.h"

ccBehaviourPlayer::ccBehaviourPlayer (ccBehaviourLayer* bl, iCelEntity* entity)
	: ccBehaviourBase (bl, entity)
{
  id_pckeyinput_forward1 = pl->FetchStringID ("pckeyinput_forward1");
  id_pckeyinput_forward0 = pl->FetchStringID ("pckeyinput_forward0");
  id_pckeyinput_backward1 = pl->FetchStringID ("pckeyinput_backward1");
  id_pckeyinput_backward0 = pl->FetchStringID ("pckeyinput_backward0");
  id_pckeyinput_rotateleft1 = pl->FetchStringID ("pckeyinput_rotateleft1");
  id_pckeyinput_rotateleft0 = pl->FetchStringID ("pckeyinput_rotateleft0");
  id_pckeyinput_rotateright1 = pl->FetchStringID ("pckeyinput_rotateright1");
  id_pckeyinput_rotateright0 = pl->FetchStringID ("pckeyinput_rotateright0");
  id_pckeyinput_strafeleft1 = pl->FetchStringID ("pckeyinput_strafeleft1");
  id_pckeyinput_strafeleft0 = pl->FetchStringID ("pckeyinput_strafeleft0");
  id_pckeyinput_straferight1 = pl->FetchStringID ("pckeyinput_straferight1");
  id_pckeyinput_straferight0 = pl->FetchStringID ("pckeyinput_straferight0");
  id_pckeyinput_jump1 = pl->FetchStringID ("pckeyinput_jump1");
  id_pckeyinput_jump0 = pl->FetchStringID ("pckeyinput_jump0");
  id_pckeyinput_lookup1 = pl->FetchStringID ("pckeyinput_lookup1");
  id_pckeyinput_lookup0 = pl->FetchStringID ("pckeyinput_lookup0");
  id_pckeyinput_lookdown1 = pl->FetchStringID ("pckeyinput_lookdown1");
  id_pckeyinput_lookdown0 = pl->FetchStringID ("pckeyinput_lookdown0");
  id_pckeyinput_center1 = pl->FetchStringID ("pckeyinput_center1");
  id_pckeyinput_run1 = pl->FetchStringID ("pckeyinput_run1");
  id_pckeyinput_run0 = pl->FetchStringID ("pckeyinput_run0");
  id_pckeyinput_cammode1 = pl->FetchStringID ("pckeyinput_cammode1");
  id_pckeyinput_fire1 = pl->FetchStringID ("pckeyinput_fire1");
  id_pckeyinput_fire0 = pl->FetchStringID ("pckeyinput_fire0");

  id_pckeyinput_clip_no = pl->FetchStringID ("pckeyinput_clip_no1");
  id_pckeyinput_clip_1 = pl->FetchStringID ("pckeyinput_clip_11");
  id_pckeyinput_clip_2 = pl->FetchStringID ("pckeyinput_clip_21");
  id_pckeyinput_clip_3 = pl->FetchStringID ("pckeyinput_clip_31");
  id_pckeyinput_clip_4 = pl->FetchStringID ("pckeyinput_clip_41");

  id_pckeyinput_teleport1 = pl->FetchStringID ("pckeyinput_teleport1");

  mouse_driver = CS_QUERY_REGISTRY (object_reg, iMouseDriver);
  cdsys = CS_QUERY_REGISTRY (object_reg, iCollideSystem);
}

ccBehaviourPlayer::~ccBehaviourPlayer ()
{
}

iPcActorMove* ccBehaviourPlayer::GetActorMove ()
{
  if (!pcactormove)
  {
    pcactormove = CEL_QUERY_PROPCLASS_ENT (entity, iPcActorMove);
    CS_ASSERT (pcactormove != 0);
  }
  return pcactormove;
}

iPcCamera* ccBehaviourPlayer::GetCamera ()
{
  if (!pccamera)
  {
    pccamera = CEL_QUERY_PROPCLASS_ENT (entity, iPcCamera);
    CS_ASSERT (pccamera != 0);
  }
  return pccamera;
}

iPcMesh* ccBehaviourPlayer::GetMesh ()
{
  if (!pcmesh)
  {
    pcmesh = CEL_QUERY_PROPCLASS_ENT (entity, iPcMesh);
    CS_ASSERT (pcmesh != 0);
  }
  return pcmesh;
}

bool ccBehaviourPlayer::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  GetActorMove ();
  GetCamera ();
  if (msg_id == id_pckeyinput_forward1)
    pcactormove->Forward (true);
  else if (msg_id == id_pckeyinput_forward0)
    pcactormove->Forward (false);
  else if (msg_id == id_pckeyinput_backward1)
    pcactormove->Backward (true);
  else if (msg_id == id_pckeyinput_backward0)
    pcactormove->Backward (false);
  else if (msg_id == id_pckeyinput_rotateleft1)
    pcactormove->RotateLeft (true);
  else if (msg_id == id_pckeyinput_rotateleft0)
    pcactormove->RotateLeft (false);
  else if (msg_id == id_pckeyinput_rotateright1)
    pcactormove->RotateRight (true);
  else if (msg_id == id_pckeyinput_rotateright0)
    pcactormove->RotateRight (false);
  else if (msg_id == id_pckeyinput_strafeleft1)
    pcactormove->StrafeLeft (true);
  else if (msg_id == id_pckeyinput_strafeleft0)
    pcactormove->StrafeLeft (false);
  else if (msg_id == id_pckeyinput_straferight1)
    pcactormove->StrafeRight (true);
  else if (msg_id == id_pckeyinput_straferight0)
    pcactormove->StrafeRight (false);
  else if (msg_id == id_pckeyinput_jump1)
    pcactormove->Jump ();
  else if (msg_id == id_pckeyinput_run1)
    pcactormove->Run (true);
  else if (msg_id == id_pckeyinput_lookup1)
    pccamera->SetPitchVelocity (1.0f);
  else if (msg_id == id_pckeyinput_lookup0)
    pccamera->SetPitchVelocity (0.0f);
  else if (msg_id == id_pckeyinput_lookdown1)
    pccamera->SetPitchVelocity (-1.0f);
  else if (msg_id == id_pckeyinput_lookdown0)
    pccamera->SetPitchVelocity (0.0f);
  else if (msg_id == id_pckeyinput_center1)
    pccamera->CenterCamera ();
  else if (msg_id == id_pckeyinput_run0)
    pcactormove->Run (false);
  else if (msg_id == id_pckeyinput_fire1)
    StartFiringWeapon ();
  else if (msg_id == id_pckeyinput_fire0)
    StopFiringWeapon ();
  else if (msg_id == id_pckeyinput_cammode1)
  {
    pcactormove->ToggleCameraMode ();
    printf ("%s\n", pccamera->GetModeName ()); fflush (stdout);
  }
  else if (msg_id == id_pckeyinput_clip_no)
  {
    pccamera->DisableDistanceClipping ();
    printf ("Disabled distance clipping!\n"); fflush (stdout);
  }
  else if (msg_id == id_pckeyinput_clip_1)
  {
    pccamera->EnableFixedDistanceClipping (60.0);
    printf ("Fixed distance clipping at 60!\n"); fflush (stdout);
  }
  else if (msg_id == id_pckeyinput_clip_2)
  {
    pccamera->EnableFixedDistanceClipping (120.0);
    printf ("Fixed distance clipping at 120!\n"); fflush (stdout);
  }
  else if (msg_id == id_pckeyinput_clip_3)
  {
    pccamera->EnableAdaptiveDistanceClipping (30.0, 40.0, 30.0);
    printf ("Adaptive clipping: minfps=30 maxfps=40 mindist=30!\n");
    fflush (stdout);
  }
  else if (msg_id == id_pckeyinput_clip_4)
  {
    pccamera->EnableAdaptiveDistanceClipping (40.0, 50.0, 20.0);
    printf ("Adaptive clipping: minfps=40 maxfps=50 mindist=20!\n");
    fflush (stdout);
  }
  else if (msg_id == id_pckeyinput_teleport1)
    Teleport ();
  else
    return false;

  return true;
}

iMeshWrapper* ccBehaviourPlayer::FindMouseTarget (csVector3& isect,
	float targetlimit)
{
  csVector3 v;
  iCamera* camera = GetCamera ()->GetCamera ();
  // Setup perspective vertex, invert mouse Y axis.
  csVector2 p (mouse_driver->GetLastX (), camera->GetShiftY() * 2
  	- mouse_driver->GetLastY ());

  camera->InvPerspective (p, targetlimit, v);
  csVector3 end = camera->GetTransform ().This2Other (v);

  iSector* sector = camera->GetSector ();
  CS_ASSERT (sector != 0);
  csVector3 origin = camera->GetTransform ().GetO2TTranslation ();

  csIntersectingTriangle closest_tri;
  iMeshWrapper* sel;
  float sqdist = csColliderHelper::TraceBeam (cdsys, sector,
	origin, end, true,
	closest_tri, isect, &sel);
  if (sqdist > targetlimit * targetlimit) sel = 0;
  if (sel == 0)
  {
    isect = end;
  }
  return sel;
}

void ccBehaviourPlayer::StartFiringWeapon ()
{
  // @@@ In future we might want to make the gun entity control
  // this instead of the player entity. For now we have no gun entity
  // so we do it here.

  csVector3 target;
  // @@@ 200 should be a configurable target limit specific for a weapon.
  iMeshWrapper* target_mesh = FindMouseTarget (target, 200);

  // @@@ 'cc_laserbeam' shoulde be a configurable behaviour.
  weapon_effect = pl->CreateEntity ("ent_weapon_effect",
  	bl, "cc_laserbeam",
	"pcmesh",
	0);
  csRef<iCCBehaviourWeaponEffect> effect_behaviour = SCF_QUERY_INTERFACE (
  	weapon_effect->GetBehaviour (), iCCBehaviourWeaponEffect);
  if (effect_behaviour)
  {
    effect_behaviour->InitEffect (GetMesh (), target);
  }
}

void ccBehaviourPlayer::StopFiringWeapon ()
{
  // If our weapon effect is still here we cancel it now.
  if (weapon_effect)
  {
    csRef<iCCBehaviourWeaponEffect> effect_behaviour = SCF_QUERY_INTERFACE (
  	  weapon_effect->GetBehaviour (), iCCBehaviourWeaponEffect);
    if (effect_behaviour)
    {
      effect_behaviour->StopEffect ();
    }
  }
}

void ccBehaviourPlayer::Teleport ()
{
  // Note! This teleport function depends on
  // pczonemanager->FindStartLocations() which can only find start locations
  // in regions that are loaded! So you can't teleport to regions that are
  // not yet in memory. We need a better teleport function in the future
  // that doesn't have this limitation.

  csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (entity, iPcMesh);
  csRef<iPcZoneManager> pczonemanager = CEL_QUERY_PROPCLASS_ENT (
    	bl->GetApplication ()->GetLevelEntity (),
    	iPcZoneManager);

  scfStringArray regionnames;
  scfStringArray startnames;
  scfString last_regionname;
  scfString last_startname;
  pczonemanager->GetLastStartLocation (&last_regionname, &last_startname);
  pczonemanager->FindStartLocations (&regionnames, &startnames);

  size_t i;
  size_t curidx = 0;
  for (i = 0 ; i < regionnames.Length () ; i++)
  {
    if (strcmp (last_regionname, regionnames.Get (i)) == 0 &&
        strcmp (last_startname, startnames.Get (i)) == 0)
      curidx = i;
  }
  curidx++;
  if (curidx >= regionnames.Length ()) curidx = 0;
  if (pczonemanager->PointMesh (pcmesh, regionnames.Get (curidx),
  	startnames.Get (curidx)) != CEL_ZONEERROR_OK)
    bl->GetApplication ()->ReportError (
      	"Error teleporting to region '%s' (start '%s')!",
	regionnames.Get (curidx),
	startnames.Get (curidx));
}

