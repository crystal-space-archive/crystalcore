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

#include <config.h>

// CS Includes
#include "csgeom/vector3.h"

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/linmove.h"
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

  forward = false;
  backward = false;
  straferight = false;
  strafeleft = false;
  rotateright = false;
  rotateleft = false;
  autorun = false;
  running = false;
}

ccBehaviourPlayer::~ccBehaviourPlayer ()
{
}

iPcLinearMovement* ccBehaviourPlayer::GetLinMove ()
{
  if (!pclinmove)
  {
    pclinmove = CEL_QUERY_PROPCLASS_ENT (entity, iPcLinearMovement);
    CS_ASSERT (pclinmove != 0);
  }
  return pclinmove;
}

void ccBehaviourPlayer::HandleMovement (bool jump)
{
  GetLinMove ();

  float movementspeed;
  if (running)
    movementspeed = 5.0;
  else
    movementspeed = 2.0;

  csVector3 velocity;
  pclinmove->GetVelocity (velocity);

  if ((autorun || forward) && straferight)
  {
    velocity.x = -0.75 * movementspeed;
    velocity.z = -0.75 * movementspeed;
  }
  else if ((autorun || forward) && strafeleft)
  {
    velocity.x = 0.75 * movementspeed;
    velocity.z = -0.75 * movementspeed;
  }
  else if (autorun || forward)
  {
    velocity.x = 0;
    velocity.z = -movementspeed;
  }
  else if (backward && straferight)
  {
    velocity.x = -0.75 * movementspeed;
    velocity.z = 0.75 * movementspeed;
  }
  else if (backward && strafeleft)
  {
    velocity.x = 0.75 * movementspeed;
    velocity.z = 0.75 * movementspeed;
  }
  else if (backward)
  {
    velocity.x = 0;
    velocity.z = movementspeed;
  }
  else if (straferight)
  {
    velocity.x = -movementspeed;
    velocity.z = 0;
  }
  else if (strafeleft)
  {
    velocity.x = movementspeed;
    velocity.z = 0;
  }
  else
  {
    velocity.x = 0;
    velocity.z = 0;
  }
  pclinmove->SetVelocity (velocity);

  if (rotateright)
    pclinmove->SetRotation (csVector3 (0, -1.75, 0));
  else if (rotateleft)
    pclinmove->SetRotation (csVector3 (0, 1.75, 0));
  else
    pclinmove->SetRotation (csVector3 (0));

  if (jump && pclinmove->IsOnGround ())
  {
    velocity.y = 6.31f;
    pclinmove->SetVelocity (velocity);
  }
}

bool ccBehaviourPlayer::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  if (msg_id == id_pckeyinput_forward1)
  {
    forward = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_forward0)
  {
    forward = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_backward1)
  {
    backward = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_backward0)
  {
    backward = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_rotateleft1)
  {
    rotateleft = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_rotateleft0)
  {
    rotateleft = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_rotateright1)
  {
    rotateright = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_rotateright0)
  {
    rotateright = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_strafeleft1)
  {
    strafeleft = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_strafeleft0)
  {
    strafeleft = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_straferight1)
  {
    straferight = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_straferight0)
  {
    straferight = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_jump1)
  {
    HandleMovement (true);
  }
  else if (msg_id == id_pckeyinput_jump0)
  {
  }
  else if (msg_id == id_pckeyinput_run1)
  {
    if (!autorun) running = true;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_run0)
  {
    if (!autorun) running = false;
    HandleMovement (false);
  }
  else if (msg_id == id_pckeyinput_cammode1)
  {
    csRef<iPcCamera> pccamera = CEL_QUERY_PROPCLASS_ENT (entity, iPcCamera);
    iPcCamera::CameraMode mode = pccamera->GetMode ();
    const char* mode_str;
    switch (mode)
    {
      case iPcCamera::freelook:
        mode = iPcCamera::firstperson;
	mode_str = "firstperson";
	break;
      case iPcCamera::firstperson:
        mode = iPcCamera::thirdperson;
	mode_str = "thirdperson";
	break;
      case iPcCamera::thirdperson:
        mode = iPcCamera::m64_thirdperson;
	mode_str = "m64_thirdperson";
	break;
      case iPcCamera::m64_thirdperson:
        mode = iPcCamera::lara_thirdperson;
	mode_str = "lara_thirdperson";
	break;
      case iPcCamera::lara_thirdperson:
        mode = iPcCamera::freelook;
	mode_str = "freelook";
	break;
      default:
        mode_str = "unknown";
        break;
    }
    pccamera->SetMode (mode);
    printf ("%s\n", mode_str); fflush (stdout);
  }
  else
  {
    return false;
  }
  return true;
}

