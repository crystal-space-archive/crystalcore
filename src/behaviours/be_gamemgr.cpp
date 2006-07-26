/*
    Copyright (C) 2005-2006 by Jorrit Tyberghein
    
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
#include "csgeom/math3d.h"
#include "iengine/engine.h"
#include "iengine/sector.h"
#include "iengine/region.h"
#include "iengine/mesh.h"
#include "iengine/movable.h"

// CEL Includes
#include "celtool/stdparams.h"
#include "physicallayer/pl.h"
#include "physicallayer/entity.h"
#include "physicallayer/datatype.h"
#include "physicallayer/propclas.h"
#include "propclass/zone.h"
#include "propclass/mesh.h"

// CC Includes
#include "be_gamemgr.h"
#include "../behaviourlayer.h"
#include "../application.h"

ccBehaviourGameManager::ccBehaviourGameManager (
    	ccBehaviourLayer* bl, iCelEntity* entity) :
	ccBehaviourBase (bl, entity)
{
  id_cc_startgame = pl->FetchStringID ("cc_startgame");
  id_cc_starttest = pl->FetchStringID ("cc_starttest");
  id_cc_exitgame = pl->FetchStringID ("cc_exitgame");
  id_cc_exit = pl->FetchStringID ("cc_exit");
  id_cc_areadamage = pl->FetchStringID ("cc_areadamage");
  id_cc_explosion = pl->FetchStringID ("cc_explosion");
  id_damage_amount = pl->FetchStringID ("cel.parameter.amount");
  id_damage_source = pl->FetchStringID ("cel.parameter.source");
  id_damage_sector = pl->FetchStringID ("cel.parameter.sector");
  id_damage_position = pl->FetchStringID ("cel.parameter.position");
  id_damage_type = pl->FetchStringID ("cel.parameter.type");

  msg_params = new celVariableParameterBlock ();
  msg_params->SetParameterDef (0, id_damage_amount, "amount");
  msg_params->SetParameterDef (1, id_damage_source, "source");
  msg_params->SetParameterDef (2, id_damage_sector, "sector");
  msg_params->SetParameterDef (3, id_damage_position, "position");
  msg_params->SetParameterDef (4, id_damage_type, "type");

  explosion_number = 0;
}

ccBehaviourGameManager::~ccBehaviourGameManager ()
{
  delete msg_params;
}

bool ccBehaviourGameManager::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  CrystalCore* app = bl->GetApplication ();

  if (msg_id == id_cc_startgame)
  {
    printf ("################ Activating Game Screen #################\n");
    fflush (stdout);
    iCelEntity* ent = pl->FindEntity ("cc_screenmanager");
    if (!ent)
    {
      printf ("Can't find 'cc_screenmanager'!\n");
      fflush (stdout);
    }
    celData ret;
    celOneParameterBlock* params = new celOneParameterBlock ();
    params->SetParameterDef (pl->FetchStringID ("cel.parameter.screen"), "screen");
    params->GetParameter (0).Set ("game");
    ent->GetBehaviour ()->SendMessage ("cc_switchscreen", 0, ret, params);
    params->DecRef ();
    return true;
  }
  else if (msg_id == id_cc_starttest)
  {
    printf ("################ Activating Game Test Screen #################\n");
    fflush (stdout);
    iCelEntity* ent = pl->FindEntity ("cc_screenmanager");
    if (!ent)
    {
      printf ("Can't find 'cc_screenmanager'!\n");
      fflush (stdout);
    }
    celData ret;
    celOneParameterBlock* params = new celOneParameterBlock ();
    params->SetParameterDef (pl->FetchStringID ("cel.parameter.screen"), "screen");
    params->GetParameter (0).Set ("test");
    ent->GetBehaviour ()->SendMessage ("cc_switchscreen", 0, ret, params);
    params->DecRef ();
    return true;
  }
  else if (msg_id == id_cc_exitgame)
  {
    printf ("################ Activating Start Screen #################\n");
    fflush (stdout);
    iCelEntity* ent = pl->FindEntity ("cc_screenmanager");
    if (!ent)
    {
      printf ("Can't find 'cc_screenmanager'!\n");
      fflush (stdout);
    }
    celData ret;
    celOneParameterBlock* params = new celOneParameterBlock ();
    params->SetParameterDef (pl->FetchStringID ("cel.parameter.screen"), "screen");
    params->GetParameter (0).Set ("start");
    ent->GetBehaviour ()->SendMessage ("cc_switchscreen", 0, ret, params);
    params->DecRef ();
    return true;
  }
  else if (msg_id == id_cc_exit)
  {
    app->Exit ();
    return true;
  }
  else if (msg_id == id_cc_areadamage)
  {
    AreaDamage (params);
    return true;
  }
  else if (msg_id == id_cc_explosion)
  {
    DoExplosion (params);
    return true;
  }
  return false;
}

void ccBehaviourGameManager::AreaDamage (iCelParameterBlock* params)
{
  CEL_FETCH_LONG_PAR (amount, params, id_damage_amount);
  if (!p_amount) amount = 1;
  CEL_FETCH_STRING_PAR (source, params, id_damage_source);
  CEL_FETCH_STRING_PAR (sector, params, id_damage_sector);
  if (!p_sector)
  {
    bl->GetApplication ()->ReportError (
      	"Missing 'sector' in 'cc_areadamage' message!");
    return;
  }
  CEL_FETCH_VECTOR3_PAR (position, params, id_damage_position);
  if (!p_position)
  {
    bl->GetApplication ()->ReportError (
      	"Missing 'position' in 'cc_areadamage' message!");
    return;
  }
  CEL_FETCH_STRING_PAR (type, params, id_damage_type);
  if (!p_type) type = "cc_damage_force";

  iEngine* engine = bl->GetApplication ()->GetEngine ();
  iSector* sector_ptr = engine->FindSector (sector);
  if (!sector_ptr)
  {
    bl->GetApplication ()->ReportError (
      	"Can't find sector '%s' in 'cc_areadamage' message!", sector);
    return;
  }

  msg_params->GetParameter (1).Set (source);
  msg_params->GetParameter (2).Set (sector);
  msg_params->GetParameter (3).Set (position);
  msg_params->GetParameter (4).Set (type);

#define MIN_FORCE 0.5f
  float max_radius = sqrt (float (amount) / MIN_FORCE);
  csRef<iCelEntityList> list = pl->FindNearbyEntities (sector_ptr, position,
  	max_radius, true);
  size_t i;
  for (i = 0 ; i < list->GetCount () ; i++)
  {
    iCelEntity* ent = list->Get (i);
    iCelBehaviour* behave = ent->GetBehaviour ();
    if (!behave) continue;
    if (source && !strcmp (source, ent->GetName ()))
      continue;	// Ignore source of explosion.

    celData ret;
    csRef<iPcMesh> pcmesh = CEL_QUERY_PROPCLASS_ENT (ent, iPcMesh);
    if (!pcmesh) continue;
    csVector3 pos = pcmesh->GetMesh ()->GetMovable ()
		->GetFullPosition ();
    float sqdist = csSquaredDist::PointPoint (pos, position);
    if (sqdist < 1) sqdist = 1;
    int new_amount = int (float (amount) / sqdist);

    msg_params->GetParameter (0).Set ((int32)new_amount);
    behave->SendMessage ("cc_damage", 0, ret, msg_params);
  }
}

void ccBehaviourGameManager::DoExplosion (iCelParameterBlock* params)
{
  CEL_FETCH_LONG_PAR (amount, params, id_damage_amount);
  if (!p_amount) amount = 1;

  CEL_FETCH_STRING_PAR (sector, params, id_damage_sector);
  if (!p_sector)
  {
    bl->GetApplication ()->ReportError (
      	"Missing 'sector' in 'cc_areadamage' message!");
    return;
  }
  CEL_FETCH_VECTOR3_PAR (position, params, id_damage_position);
  if (!p_position)
  {
    bl->GetApplication ()->ReportError (
      	"Missing 'position' in 'cc_areadamage' message!");
    return;
  }

  iCelEntityTemplate* exptpl = pl->FindEntityTemplate ("explosiontpl");
  if (!exptpl)
  {
    bl->GetApplication ()->ReportError (
      	"The entity template 'explosiontpl' is missing!");
    return;
  }
  csString amount_str;
  amount_str.Format ("%ld", amount);
  csString position_str;
  position_str.Format ("%g,%g,%g", position.x, position.y, position.z);
  csString entname = "explosion";
  entname += explosion_number++;
  iCelEntity* exp = pl->CreateEntity (exptpl, entname,
      "amount", (const char*)amount_str,
      "position", (const char*)position_str,
      "sector", sector,
      CEL_PARAM_END);
  if (!exp)
  {
    bl->GetApplication ()->ReportError (
      	"Error creating explosion entity from 'explosiontpl'!");
    return;
  }
}

