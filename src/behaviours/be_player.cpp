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

// CC Includes
#include "be_player.h"

ccBehaviourPlayer::ccBehaviourPlayer (ccBehaviourLayer* bl, iCelEntity* entity)
	: ccBehaviourBase (bl, entity)
{
  csStringSet& set = bl->GetStringSet ();
  id_pckeyinput_forward1 = set.Request ("pckeyinput_forward1");
  id_pckeyinput_forward0 = set.Request ("pckeyinput_forward0");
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

bool ccBehaviourPlayer::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  if (msg_id == id_pckeyinput_forward1)
  {
    GetLinMove ()->SetVelocity (csVector3 (0, 0, -.5));
  }
  else if (msg_id == id_pckeyinput_forward0)
  {
    GetLinMove ()->SetVelocity (csVector3 (0, 0, 0));
  }
  return false;
}
