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
#include "iengine/engine.h"
#include "iengine/sector.h"
#include "iengine/region.h"

// CEL Includes
#include "physicallayer/pl.h"
#include "propclass/zone.h"

// CC Includes
#include "be_level.h"
#include "../behaviourlayer.h"
#include "../application.h"

ccBehaviourLevel::ccBehaviourLevel (ccBehaviourLayer* bl, iCelEntity* entity) :
	ccBehaviourBase (bl, entity)
{
  id_pczonemanager_addregion = pl->FetchStringID ("pczonemanager_addregion");
  id_pczonemanager_remregion = pl->FetchStringID ("pczonemanager_remregion");
  id_pczonemanager_startloading = pl->FetchStringID (
  	"pczonemanager_startloading");
  id_pczonemanager_stoploading = pl->FetchStringID (
	"pczonemanager_stoploading");
  id_pczonemanager_errorloading = pl->FetchStringID (
  	"pczonemanager_errorloading");
  id_par_region = pl->FetchStringID ("cel.parameter.region");
}

ccBehaviourLevel::~ccBehaviourLevel ()
{
}

void ccBehaviourLevel::LoadEntitiesInRegion (iCelRegion* region)
{
  CrystalCore* app = bl->GetApplication ();
  // @@@@@ We need some kind of error reporting!!!

  // Now we traverse all newly loaded sectors so that we can
  // create the requested entities in them.
  // Find our region (CreateRegion() will find the region if the region
  // already exists).
  const char* regname = region->GetName ();
  iEngine* engine = app->GetEngine ();
  iRegion* reg = engine->CreateRegion (regname);
  int i;
  iSectorList* sl = engine->GetSectors ();
  for (i = 0 ; i < sl->GetCount () ; i++)
  {
    iSector* sector = sl->Get (i);
    // Only create entities if the sector is in the current region.
    if (reg->IsInRegion (sector->QueryObject ()))
      if (!app->CreateEntitiesFromMap (sector, region))
        return;
  }
}

bool ccBehaviourLevel::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  if (msg_id == id_pczonemanager_addregion)
  {
    const celData* region_par = params->GetParameter (id_par_region);
    CS_ASSERT (region_par != 0);
    csRef<iCelRegion> region = SCF_QUERY_INTERFACE (region_par->value.ibase,
    	iCelRegion);
    CS_ASSERT ((iCelRegion*)region != 0);
    LoadEntitiesInRegion (region);
    return true;
  }
  else if (msg_id == id_pczonemanager_startloading)
  {
    printf ("Start loading!\n");
    fflush (stdout);
    return true;
  }
  else if (msg_id == id_pczonemanager_stoploading)
  {
    printf ("Stop loading!\n");
    fflush (stdout);
    return true;
  }
  else if (msg_id == id_pczonemanager_errorloading)
  {
    return bl->GetApplication ()->ReportError (
    	"Error loading level! You can download the levels from:\n"
	"http://www.crystalspace3d.org/support/crystalcore/\n"
	"See instructions in README.TXT.");
  }
  return false;
}

