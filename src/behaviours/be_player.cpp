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
#include "iengine/mesh.h"
#include "imesh/object.h"
#include "imesh/spritecal3d.h"

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/actormove.h"
#include "propclass/camera.h"

// CC Includes
#include "be_player.h"

ccBehaviourPlayer::ccBehaviourPlayer (ccBehaviourLayer* bl, iCelEntity* entity)
	: ccBehaviourBase (bl, entity)
{
  csStringSet& set = bl->GetStringSet ();
  id_pckeyinput_forward1 = set.Request ("pckeyinput_forward1");
  id_pckeyinput_forward0 = set.Request ("pckeyinput_forward0");
  id_pckeyinput_backward1 = set.Request ("pckeyinput_backward1");
  id_pckeyinput_backward0 = set.Request ("pckeyinput_backward0");
  id_pckeyinput_rotateleft1 = set.Request ("pckeyinput_rotateleft1");
  id_pckeyinput_rotateleft0 = set.Request ("pckeyinput_rotateleft0");
  id_pckeyinput_rotateright1 = set.Request ("pckeyinput_rotateright1");
  id_pckeyinput_rotateright0 = set.Request ("pckeyinput_rotateright0");
  id_pckeyinput_strafeleft1 = set.Request ("pckeyinput_strafeleft1");
  id_pckeyinput_strafeleft0 = set.Request ("pckeyinput_strafeleft0");
  id_pckeyinput_straferight1 = set.Request ("pckeyinput_straferight1");
  id_pckeyinput_straferight0 = set.Request ("pckeyinput_straferight0");
  id_pckeyinput_jump1 = set.Request ("pckeyinput_jump1");
  id_pckeyinput_jump0 = set.Request ("pckeyinput_jump0");
  id_pckeyinput_run1 = set.Request ("pckeyinput_run1");
  id_pckeyinput_run0 = set.Request ("pckeyinput_run0");
  id_pckeyinput_cammode1 = set.Request ("pckeyinput_cammode1");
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

bool ccBehaviourPlayer::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  GetActorMove ();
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
  else if (msg_id == id_pckeyinput_run0)
    pcactormove->Run (false);
  else if (msg_id == id_pckeyinput_cammode1)
  {
    pcactormove->ToggleCameraMode ();
    csRef<iPcCamera> pccamera = CEL_QUERY_PROPCLASS_ENT (entity, iPcCamera);
    printf ("%s\n", pccamera->GetModeName ()); fflush (stdout);
  }
  else
  {
    return false;
  }
  return true;
}

