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
#include "csgeom/vector3.h"
#include "csgeom/math3d.h"
#include "csutil/scfstr.h"
#include "csutil/scfstringarray.h"
#include "iutil/object.h"
#include "iutil/virtclk.h"
#include "iutil/cfgmgr.h"

#include "iengine/mesh.h"
#include "iengine/movable.h"
#include "iengine/sector.h"
#include "imesh/object.h"
#include "imesh/spritecal3d.h"
#include "ivideo/graph3d.h"
#include "ivideo/graph2d.h"
#include "isndsys/ss_stream.h"
#include "isndsys/ss_source.h"
#include "isndsys/ss_manager.h"
#include "isndsys/ss_renderer.h"

// CEL Includes
#include "celtool/stdparams.h"
#include "physicallayer/pl.h"
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/actormove.h"
#include "propclass/defcam.h"
#include "propclass/zone.h"
#include "propclass/mesh.h"
#include "propclass/prop.h"
#include "propclass/inv.h"
#include "propclass/chars.h"

// CC Includes
#include "application.h"
#include "be_player.h"

ccBehaviourPlayer::ccBehaviourPlayer (ccBehaviourLayer* bl, iCelEntity* entity)
	: ccBehaviourBase (bl, entity)
{
  id_pccommandinput_forward1 = pl->FetchStringID ("pccommandinput_forward1");
  id_pccommandinput_forward0 = pl->FetchStringID ("pccommandinput_forward0");
  id_pccommandinput_backward1 = pl->FetchStringID ("pccommandinput_backward1");
  id_pccommandinput_backward0 = pl->FetchStringID ("pccommandinput_backward0");
  id_pccommandinput_rotateleft1 = pl->FetchStringID ("pccommandinput_rotateleft1");
  id_pccommandinput_rotateleft0 = pl->FetchStringID ("pccommandinput_rotateleft0");
  id_pccommandinput_rotateright1 = pl->FetchStringID ("pccommandinput_rotateright1");
  id_pccommandinput_rotateright0 = pl->FetchStringID ("pccommandinput_rotateright0");
  id_pccommandinput_strafeleft1 = pl->FetchStringID ("pccommandinput_strafeleft1");
  id_pccommandinput_strafeleft0 = pl->FetchStringID ("pccommandinput_strafeleft0");
  id_pccommandinput_straferight1 = pl->FetchStringID ("pccommandinput_straferight1");
  id_pccommandinput_straferight0 = pl->FetchStringID ("pccommandinput_straferight0");
  id_pccommandinput_jump1 = pl->FetchStringID ("pccommandinput_jump1");
  id_pccommandinput_jump0 = pl->FetchStringID ("pccommandinput_jump0");
  id_pccommandinput_lookup1 = pl->FetchStringID ("pccommandinput_lookup1");
  id_pccommandinput_lookup0 = pl->FetchStringID ("pccommandinput_lookup0");
  id_pccommandinput_lookdown1 = pl->FetchStringID ("pccommandinput_lookdown1");
  id_pccommandinput_lookdown0 = pl->FetchStringID ("pccommandinput_lookdown0");
  id_pccommandinput_center1 = pl->FetchStringID ("pccommandinput_center1");
  id_pccommandinput_run1 = pl->FetchStringID ("pccommandinput_run1");
  id_pccommandinput_run0 = pl->FetchStringID ("pccommandinput_run0");
  id_pccommandinput_cammode1 = pl->FetchStringID ("pccommandinput_cammode1");
  id_pccommandinput_fire1 = pl->FetchStringID ("pccommandinput_fire1");
  id_pccommandinput_fire0 = pl->FetchStringID ("pccommandinput_fire0");

  id_pccommandinput_clip_no = pl->FetchStringID ("pccommandinput_clip_no1");
  id_pccommandinput_clip_1 = pl->FetchStringID ("pccommandinput_clip_11");
  id_pccommandinput_clip_2 = pl->FetchStringID ("pccommandinput_clip_21");
  id_pccommandinput_clip_3 = pl->FetchStringID ("pccommandinput_clip_31");
  id_pccommandinput_clip_4 = pl->FetchStringID ("pccommandinput_clip_41");

  id_pccommandinput_teleport1 = pl->FetchStringID ("pccommandinput_teleport1");
  id_pccommandinput_pickup1 = pl->FetchStringID ("pccommandinput_pickup1");

  id_pccommandinput_mousemove = pl->FetchStringID ("pccommandinput_mousemove");

  id_pctimer_wakeupframe = pl->FetchStringID ("pctimer_wakeupframe");

  id_cc_damage = pl->FetchStringID ("cc_damage");
  id_cc_drop = pl->FetchStringID ("cc_drop");
  id_damage_amount = pl->FetchStringID ("cel.parameter.amount");
  id_damage_source = pl->FetchStringID ("cel.parameter.source");
  id_damage_sector = pl->FetchStringID ("cel.parameter.sector");
  id_damage_position = pl->FetchStringID ("cel.parameter.position");
  id_damage_type = pl->FetchStringID ("cel.parameter.type");

  id_x = pl->FetchStringID ("cel.parameter.x");
  id_y = pl->FetchStringID ("cel.parameter.y");

  laser_number = 0;

  max_pickuprange = 3.0f;
  max_targetrange = 20.0f;
  hor_factor = 0.4f;
  vert_factor = 2.4f;
  inverted = false;

  vc = csQueryRegistry<iVirtualClock> (object_reg);
  last_ticks = (csTicks)~0;
  last_x = last_y = 0.0f;
  totdelta = 0.0f;

  csRef<iGraphics3D> g3d = csQueryRegistry<iGraphics3D> (object_reg);
  g2d = g3d->GetDriver2D ();
  frame_width = g2d->GetWidth();
  frame_height = g2d->GetHeight();
  g2d->SetMouseCursor (csmcNone);
}

ccBehaviourPlayer::~ccBehaviourPlayer ()
{
  g2d->SetMouseCursor (csmcArrow);
}

iPcActorMove* ccBehaviourPlayer::GetActorMove ()
{
  if (!pcactormove)
  {
    pcactormove = CEL_QUERY_PROPCLASS_ENT (entity, iPcActorMove);
  }
  return pcactormove;
}

iPcDefaultCamera* ccBehaviourPlayer::GetCamera ()
{
  if (!pccamera)
  {
    pccamera = CEL_QUERY_PROPCLASS_ENT (entity, iPcDefaultCamera);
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

iPcInventory* ccBehaviourPlayer::GetInv ()
{
  if (!pcinv)
  {
    pcinv = CEL_QUERY_PROPCLASS_ENT (entity, iPcInventory);
  }
  return pcinv;
}

bool ccBehaviourPlayer::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  GetActorMove ();
  GetCamera ();
  if (msg_id == id_pctimer_wakeupframe)
  {
    csTicks cur_ticks = vc->GetCurrentTicks ();
    if (last_ticks == (csTicks)~0)
    {
      // Do nothing for first time.
      last_ticks = cur_ticks;
      g2d->SetMousePosition (frame_width / 2, frame_height / 2);
      return true;
    }
    float delta = float (cur_ticks - last_ticks);
    last_ticks = cur_ticks;
    totdelta += delta;

    if (totdelta >= 100.0f)
    {
      if (inverted) last_y = -last_y;
      float abs_x = fabs (last_x);
      float abs_y = fabs (last_y);
      if ((abs_x > 0.0001 || abs_y > 0.0001) && abs_x < .4 && abs_y < .4)
      {
        pccamera->MovePitch ((-last_y) * vert_factor);
        float s = pcactormove->GetRotationSpeed();
        pcactormove->SetRotationSpeed (fabs (last_x) * hor_factor * 100.0f);
        if (fabs (last_x) < 0.0001f)
        {
          pcactormove->RotateRight(false);
          pcactormove->RotateLeft(false);
        }
        else if (last_x > 0)
        {
          pcactormove->RotateRight(true);
          pcactormove->RotateLeft(false);
        }
        else
        {
          pcactormove->RotateLeft(true);
          pcactormove->RotateRight(false);
        }
        pcactormove->SetRotationSpeed (s); // Reset setting
      }
      else
      {
        pcactormove->RotateRight(false);
        pcactormove->RotateLeft(false);
      }

      totdelta -= 100.0f;
      if (totdelta >= 100.0f) totdelta = 0.0f;
      g2d->SetMousePosition (frame_width / 2, frame_height / 2);
      last_x = last_y = 0.0f;
    }
  }
  else if (msg_id == id_pccommandinput_mousemove)
  {
    CEL_FETCH_FLOAT_PAR (x, params, id_x);
    CEL_FETCH_FLOAT_PAR (y, params, id_y);
    last_x = x;
    last_y = y;
  }
  else if (msg_id == id_pccommandinput_forward1)
    pcactormove->Forward (true);
  else if (msg_id == id_pccommandinput_forward0)
    pcactormove->Forward (false);
  else if (msg_id == id_pccommandinput_backward1)
    pcactormove->Backward (true);
  else if (msg_id == id_pccommandinput_backward0)
    pcactormove->Backward (false);
  else if (msg_id == id_pccommandinput_rotateleft1)
    pcactormove->RotateLeft (true);
  else if (msg_id == id_pccommandinput_rotateleft0)
    pcactormove->RotateLeft (false);
  else if (msg_id == id_pccommandinput_rotateright1)
    pcactormove->RotateRight (true);
  else if (msg_id == id_pccommandinput_rotateright0)
    pcactormove->RotateRight (false);
  else if (msg_id == id_pccommandinput_strafeleft1)
    pcactormove->StrafeLeft (true);
  else if (msg_id == id_pccommandinput_strafeleft0)
    pcactormove->StrafeLeft (false);
  else if (msg_id == id_pccommandinput_straferight1)
    pcactormove->StrafeRight (true);
  else if (msg_id == id_pccommandinput_straferight0)
    pcactormove->StrafeRight (false);
  else if (msg_id == id_pccommandinput_jump1)
    pcactormove->Jump ();
  else if (msg_id == id_pccommandinput_run1)
    pcactormove->Run (true);
  else if (msg_id == id_pccommandinput_run0)
    pcactormove->Run (false);
  else if (msg_id == id_pccommandinput_lookup1)
    pccamera->SetPitchVelocity (1.0f);
  else if (msg_id == id_pccommandinput_lookup0)
    pccamera->SetPitchVelocity (0.0f);
  else if (msg_id == id_pccommandinput_lookdown1)
    pccamera->SetPitchVelocity (-1.0f);
  else if (msg_id == id_pccommandinput_lookdown0)
    pccamera->SetPitchVelocity (0.0f);
  else if (msg_id == id_pccommandinput_center1)
    pccamera->CenterCamera ();
  else if (msg_id == id_pccommandinput_fire1)
    FireWeapon ();
  else if (msg_id == id_pccommandinput_cammode1)
  {
    pcactormove->ToggleCameraMode ();
    printf ("%s\n", pccamera->GetModeName ()); fflush (stdout);
  }
  else if (msg_id == id_pccommandinput_clip_no)
  {
    pccamera->DisableDistanceClipping ();
    printf ("Disabled distance clipping!\n"); fflush (stdout);
  }
  else if (msg_id == id_pccommandinput_clip_1)
  {
    pccamera->EnableFixedDistanceClipping (60.0);
    printf ("Fixed distance clipping at 60!\n"); fflush (stdout);
  }
  else if (msg_id == id_pccommandinput_clip_2)
  {
    pccamera->EnableFixedDistanceClipping (120.0);
    printf ("Fixed distance clipping at 120!\n"); fflush (stdout);
  }
  else if (msg_id == id_pccommandinput_clip_3)
  {
    pccamera->EnableAdaptiveDistanceClipping (30.0, 40.0, 30.0);
    printf ("Adaptive clipping: minfps=30 maxfps=40 mindist=30!\n");
    fflush (stdout);
  }
  else if (msg_id == id_pccommandinput_clip_4)
  {
    pccamera->EnableAdaptiveDistanceClipping (40.0, 50.0, 20.0);
    printf ("Adaptive clipping: minfps=40 maxfps=50 mindist=20!\n");
    fflush (stdout);
  }
  else if (msg_id == id_pccommandinput_teleport1)
    Teleport ();
  else if (msg_id == id_pccommandinput_pickup1)
    Pickup ();
  else if (msg_id == id_cc_damage)
    Damage (params);
  else if (msg_id == id_cc_drop)
    Drop ();
  else
    return false;

  return true;
}

void ccBehaviourPlayer::Damage (iCelParameterBlock* params)
{
  CEL_FETCH_LONG_PAR (amount, params, id_damage_amount);
  if (!p_amount) amount = 1;
  CEL_FETCH_STRING_PAR (source, params, id_damage_source);
  if (source && !strcmp (source, entity->GetName ()))
  {
    // Don't hit the same entity!
    return;
  }
  csRef<iPcProperties> pcprop = CEL_QUERY_PROPCLASS_ENT (entity, iPcProperties);
  size_t idx = pcprop->GetPropertyIndex ("cc_health");
  if (idx != csArrayItemNotFound)
  {
    long health = pcprop->GetPropertyLong (idx);
    health -= amount;
    // @@@ Check on death!
    pcprop->SetPropertyIndex (idx, health);
  }
}

void ccBehaviourPlayer::SetPlayerSettings (
  	float max_pickuprange,
	float max_targetrange,
	float hor_factor,
	float vert_factor,
	bool inverted)
{
  ccBehaviourPlayer::max_pickuprange = max_pickuprange;
  ccBehaviourPlayer::max_targetrange = max_targetrange;
  ccBehaviourPlayer::hor_factor = hor_factor;
  ccBehaviourPlayer::vert_factor = vert_factor;
  ccBehaviourPlayer::inverted = inverted;
}

void ccBehaviourPlayer::SetSoundSettings (
        const char* pickup_sound,
        const char* drop_sound)
{
  csRef<iSndSysManager> sndmngr = csQueryRegistry<iSndSysManager> (
      object_reg);
  if (!sndmngr) return;
  if (pickup_sound && *pickup_sound)
  {
    csRef<iLoader> loader = csQueryRegistry<iLoader> (object_reg);
    iSndSysWrapper* w = loader->LoadSoundWrapper ("pickup_sound",
	pickup_sound, CS_SND3D_DISABLE);
    if (w)
    {
      csRef<iSndSysRenderer> renderer = csQueryRegistryOrLoad<
	iSndSysRenderer> (object_reg, "crystalspace.sndsys.renderer.software");
      if (!renderer) return;
      pickup_source = renderer->CreateSource (w->GetStream());
      pickup_source->SetVolume (bl->GetApplication ()->GetAppCfg ()->GetFloat (
	    "CrystalCore.Sound.UserInterface.Volume", 1.0f));
      pickup_source->GetStream ()->SetLoopState (false);
    }
  }
  if (drop_sound && *drop_sound)
  {
    csRef<iLoader> loader = csQueryRegistry<iLoader> (object_reg);
    iSndSysWrapper* w = loader->LoadSoundWrapper ("drop_sound",
	drop_sound, CS_SND3D_DISABLE);
    if (w)
    {
      csRef<iSndSysRenderer> renderer = csQueryRegistryOrLoad<
	iSndSysRenderer> (object_reg, "crystalspace.sndsys.renderer.software");
      if (!renderer) return;
      drop_source = renderer->CreateSource (w->GetStream());
      drop_source->SetVolume (bl->GetApplication ()->GetAppCfg ()->GetFloat (
	    "CrystalCore.Sound.UserInterface.Volume", 1.0f));
      drop_source->GetStream ()->SetLoopState (false);
    }
  }
}

void ccBehaviourPlayer::Pickup ()
{
  // @@@ Targetting must depend on first vs third person mode.
  iMovable* movable = GetMesh ()->GetMesh ()->GetMovable ();
  csReversibleTransform mesh_transf = movable->GetFullTransform ();
  csVector3 position = mesh_transf.GetOrigin ();

  csVector3 target;
  iMeshWrapper* target_mesh = bl->GetApplication ()->FindMouseTarget (
      target, max_pickuprange);
  iCelEntity* target_ent = 0;
  float dist = sqrt (csSquaredDist::PointPoint (position, target));
  printf ("dist=%g\n", dist);
  if (dist < max_pickuprange && target_mesh)
  {
    target_ent = pl->FindAttachedEntity (target_mesh->QueryObject ());
    if (target_ent)
    {
      csRef<iPcCharacteristics> target_char = CEL_QUERY_PROPCLASS_ENT (
	  target_ent, iPcCharacteristics);
      if (!target_char)
      {
	// @@@ Send message on screen instead!
	printf ("Can't pick up this item!\n");
	fflush (stdout);
	return;
      }
      bool has_weight = target_char->HasCharacteristic ("weight");
      if (!has_weight)
      {
	// @@@ Send message on screen instead!
	printf ("Can't pick up this item!\n");
	fflush (stdout);
	return;
      }

      printf ("picking up %s\n", target_ent->GetName ());
      fflush (stdout);
      if (!GetInv ()) return;
      if (pcinv->AddEntity (target_ent))
      {
	target_mesh->GetMovable ()->ClearSectors ();
	target_mesh->GetMovable ()->UpdateMove ();
	if (pickup_source)
	{
          pickup_source->GetStream ()->ResetPosition ();
          pickup_source->GetStream ()->Unpause ();
	}
      }
      else
      {
	// @@@ Send message on screen instead!
	printf ("Could not pick up item!\n");
	fflush (stdout);
      }
    }
  }
}

void ccBehaviourPlayer::Drop ()
{
  if (drop_source)
  {
    drop_source->GetStream ()->ResetPosition ();
    drop_source->GetStream ()->Unpause ();
  }
}

void ccBehaviourPlayer::FireWeapon ()
{
  csRef<iPcProperties> pcprop = CEL_QUERY_PROPCLASS_ENT (entity, iPcProperties);
  size_t idx = pcprop->GetPropertyIndex ("cc_ammo");
  long ammo = pcprop->GetPropertyLong (idx);
  if (ammo <= 0) return;
  pcprop->SetPropertyIndex (idx, ammo-1);

  iCelEntityTemplate* lasertpl = pl->FindEntityTemplate ("bluelasertpl");
  if (!lasertpl)
  {
    bl->GetApplication ()->ReportError (
      	"The entity template 'bluelasertpl' is missing!");
    return;
  }

  // @@@ Targetting must depend on first vs third person mode.
  iMovable* movable = GetMesh ()->GetMesh ()->GetMovable ();
  csReversibleTransform mesh_transf = movable->GetFullTransform ();
  csVector3 position = mesh_transf.GetOrigin ();
  position.x += 0.2f;
  position.y += 0.9f;

  csVector3 target;
  iMeshWrapper* target_mesh = bl->GetApplication ()->FindMouseTarget (
      target, max_targetrange);
  iCelEntity* target_ent = 0;
  if (target_mesh)
    target_ent = pl->FindAttachedEntity (target_mesh->QueryObject ());

  csString position_str;
  position_str.Format ("%g,%g,%g", position.x, position.y, position.z);
  csString target_str;
  target_str.Format ("%g,%g,%g", target.x, target.y, target.z);
  csString entname = "laser";
  entname += laser_number++;
  iCelEntity* las = pl->CreateEntity (lasertpl, entname,
      "target", (const char*)target_str,
      "target_ent", target_ent ? target_ent->GetName () : 0,
      "source_ent", "ent_player",
      "position", (const char*)position_str,
      "sector", movable->GetSectors ()->Get (0)->QueryObject ()->GetName (),
      CEL_PARAM_END);
  if (!las)
  {
    bl->GetApplication ()->ReportError (
      	"Error creating laser entity from 'bluelasertpl'!");
    return;
  }
}

void ccBehaviourPlayer::Teleport ()
{
  // Note! This teleport function depends on
  // pczonemanager->FindStartLocations() which can only find start locations
  // in regions that are loaded! So you can't teleport to regions that are
  // not yet in memory. We need a better teleport function in the future
  // that doesn't have this limitation.

  iCelEntity* level = pl->FindEntity ("ent_level");

  csRef<iPcZoneManager> pczonemanager = CEL_QUERY_PROPCLASS_ENT (
    	level, iPcZoneManager);

  scfStringArray regionnames;
  scfStringArray startnames;
  scfString last_regionname;
  scfString last_startname;
  pczonemanager->GetLastStartLocation (&last_regionname, &last_startname);
  pczonemanager->FindStartLocations (&regionnames, &startnames);

  if (regionnames.Length () == 0) return;

  size_t i;
  size_t curidx = 0;
  for (i = 0 ; i < regionnames.Length () ; i++)
  {
    if (strcmp (last_regionname, regionnames.Get (i)) == 0 &&
        last_startname && strcmp (last_startname, startnames.Get (i)) == 0)
      curidx = i;
  }
  curidx++;
  if (curidx >= regionnames.Length ()) curidx = 0;
  if (pczonemanager->PointMesh (entity->GetName (), regionnames.Get (curidx),
  	startnames.Get (curidx)) != CEL_ZONEERROR_OK)
    bl->GetApplication ()->ReportError (
      	"Error teleporting to region '%s' (start '%s')!",
	regionnames.Get (curidx),
	startnames.Get (curidx));
}

