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
#include "propclass/linmove.h"
#include "propclass/mesh.h"

// CC Includes
#include "application.h"
#include "be_teleport.h"

ccBehaviourTeleport::ccBehaviourTeleport (ccBehaviourLayer* bl,
	iCelEntity* entity) : ccBehaviourBase (bl, entity)
{
}

ccBehaviourTeleport::~ccBehaviourTeleport ()
{
}

iPcLinearMovement* ccBehaviourTeleport::GetLinMove ()
{
  if (!pclinmove)
  {
    pclinmove = CEL_QUERY_PROPCLASS_ENT (entity, iPcLinearMovement);
    CS_ASSERT (pclinmove != 0);
  }
  return pclinmove;
}

bool ccBehaviourTeleport::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  return false;
}

bool ccBehaviourTeleport::InitEntity (iSector* sector, iKeyValuePair* kvp)
{
  if (!ccBehaviourBase::InitEntity (sector, kvp))
    return false;

  // Get the position from the key value pair.
  const char* position = kvp->GetValue ("position");
  if (!position)
    return bl->GetApplication ()->ReportError (
    	"Missing 'position' attribute for cc_teleport!");
  csVector3 pos;
  // csScanStr is a little bit more powerful then sscanf.
  csScanStr (position, "%f,%f,%f", &pos.x, &pos.y, &pos.z);

  // Get the iPcMesh interface so we can load the right mesh
  // for our entity.
  csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (entity, iPcMesh);
  pcmesh->MoveMesh (sector, pos);

  // Get the destination for our teleport.
  const char* destregion = kvp->GetValue ("destregion");
  if (!destregion)
    return bl->GetApplication ()->ReportError (
    	"Missing 'destregion' attribute for cc_teleport!");
  const char* destsector = kvp->GetValue ("destsector");
  if (!destsector)
    return bl->GetApplication ()->ReportError (
    	"Missing 'destsector' attribute for cc_teleport!");
  const char* destposition = kvp->GetValue ("destposition");
  if (!destposition)
    return bl->GetApplication ()->ReportError (
    	"Missing 'destposition' attribute for cc_teleport!");

  return true;
}

