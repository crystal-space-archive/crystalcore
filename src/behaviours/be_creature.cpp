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

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/linmove.h"
#include "propclass/camera.h"

// CC Includes
#include "be_creature.h"

ccBehaviourCreature::ccBehaviourCreature (ccBehaviourLayer* bl,
	iCelEntity* entity) : ccBehaviourBase (bl, entity)
{
  //csStringSet& set = bl->GetStringSet ();
  //id_pckeyinput_cammode1 = set.Request ("pckeyinput_cammode1");
}

ccBehaviourCreature::~ccBehaviourCreature ()
{
}

iPcLinearMovement* ccBehaviourCreature::GetLinMove ()
{
  if (!pclinmove)
  {
    pclinmove = CEL_QUERY_PROPCLASS_ENT (entity, iPcLinearMovement);
    CS_ASSERT (pclinmove != 0);
  }
  return pclinmove;
}

bool ccBehaviourCreature::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  return false;
}

