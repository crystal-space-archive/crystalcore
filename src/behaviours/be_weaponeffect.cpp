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

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"

// CC Includes
#include "application.h"
#include "be_weaponeffect.h"

SCF_IMPLEMENT_IBASE_EXT (ccBehaviourWeaponEffect)
  SCF_IMPLEMENTS_INTERFACE (iCCBehaviourWeaponEffect)
SCF_IMPLEMENT_IBASE_EXT_END

ccBehaviourWeaponEffect::ccBehaviourWeaponEffect (ccBehaviourLayer* bl,
	iCelEntity* entity) : ccBehaviourBase (bl, entity)
{
}

ccBehaviourWeaponEffect::~ccBehaviourWeaponEffect ()
{
}

bool ccBehaviourWeaponEffect::InitEntity (iSector* sector, iKeyValuePair* kvp)
{
  if (!ccBehaviourBase::InitEntity (sector, kvp))
    return false;

  return true;
}

bool ccBehaviourWeaponEffect::InitEffect (iPcMesh*, const csVector3&)
{
  return true;
}

void ccBehaviourWeaponEffect::StopEffect ()
{
}

