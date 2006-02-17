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

#include "iengine/engine.h"

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/linmove.h"
#include "propclass/mesh.h"
#include "propclass/trigger.h"
#include "propclass/zone.h"

// CC Includes
#include "application.h"
#include "be_teleport.h"

ccBehaviourTeleport::ccBehaviourTeleport (ccBehaviourLayer* bl,
	iCelEntity* entity) : ccBehaviourBase (bl, entity)
{
  id_pctrigger_entityenters = pl->FetchStringID ("pctrigger_entityenters");
}

ccBehaviourTeleport::~ccBehaviourTeleport ()
{
}

bool ccBehaviourTeleport::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  if (msg_id == id_pctrigger_entityenters)
  {
    // Currently the teleport logic can only teleport players since
    // I think that's all we need here. But it wouldn't be too hard
    // to support a teleporter that can also teleport other creatures.
    // The entity that hits the teleport is a parameter of this message.
    iCelEntity* player = pl->FindEntity ("ent_player");
    if (!player)
    {
      printf ("FATAL ERROR! Can't find player to teleport!\n");
      fflush (stdout);
      return true;
    }

    iCelEntity* level = pl->FindEntity ("ent_level");

    csRef<iPcZoneManager> pczonemanager = CEL_QUERY_PROPCLASS_ENT (
    	level, iPcZoneManager);

    // To prevent a crash we temporarily increase the reference to this
    // behaviour so that when the current region is unloaded we don't have
    // a problem.
    csRef<ccBehaviourTeleport> ref_this = this;

    csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (player, iPcMesh);
    if (pczonemanager->PointMesh (player->GetName (), destregion, 0)
    	!= CEL_ZONEERROR_OK)
    {
      printf ("FATAL ERROR! Can't teleport to region '%s'!\n",
      	(const char*)destregion);
      fflush (stdout);
      return true;
    }
    csRef<iEngine> engine = CS_QUERY_REGISTRY (object_reg, iEngine);
    iSector* sector = engine->FindSector (destsector);
    if (!sector)
    {
      printf ("FATAL ERROR! Can't teleport to sector '%s' in region '%s'!\n",
      	(const char*)destsector, (const char*)destregion);
      fflush (stdout);
      return true;
    }
    pcmesh->MoveMesh (sector, destposition);

    return true;
  }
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
  if (!pcmesh)
    return bl->GetApplication ()->ReportError (
    	"Missing 'mesh' property class for cc_teleport!");
  pcmesh->MoveMesh (sector, pos);

  // Get the destination for our teleport.
  const char* dr = kvp->GetValue ("destregion");
  if (!dr)
    return bl->GetApplication ()->ReportError (
    	"Missing 'destregion' attribute for cc_teleport!");
  destregion = dr;
  const char* ds = kvp->GetValue ("destsector");
  if (!ds)
    return bl->GetApplication ()->ReportError (
    	"Missing 'destsector' attribute for cc_teleport!");
  destsector = ds;
  const char* dp = kvp->GetValue ("destposition");
  if (!dp)
    return bl->GetApplication ()->ReportError (
    	"Missing 'destposition' attribute for cc_teleport!");
  csScanStr (dp, "%f,%f,%f", &destposition.x, &destposition.y, &destposition.z);

  // Set up the teleport trigger.
  csRef<iPcTrigger> pctrigger = CEL_QUERY_PROPCLASS_ENT (entity, iPcTrigger);
  if (!pctrigger)
    return bl->GetApplication ()->ReportError (
    	"Missing 'trigger' property class for cc_teleport!");
  pctrigger->SetupTriggerSphere (sector, pos, 1.0f);
  pctrigger->EnableMessagesToSelf (true);
  pctrigger->EnableMessagesToOthers (false);

  return true;
}

