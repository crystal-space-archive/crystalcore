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

#include "ivideo/graph3d.h"
#include "imap/loader.h"
#include "iengine/engine.h"
#include "imesh/thing.h"
#include "imesh/object.h"

// CEL Includes
#include "physicallayer/propclas.h"
#include "physicallayer/entity.h"
#include "propclass/linmove.h"
#include "propclass/mesh.h"
#include "propclass/trigger.h"
#include "propclass/zone.h"

// CC Includes
#include "application.h"
#include "be_comscreenctrl.h"

ccBehaviourComScreenControl::ccBehaviourComScreenControl (ccBehaviourLayer* bl,
	iCelEntity* entity) : ccBehaviourBase (bl, entity)
{
  //id_pctrigger_entityenters = pl->FetchStringID ("pctrigger_entityenters");
}

ccBehaviourComScreenControl::~ccBehaviourComScreenControl ()
{
}

bool ccBehaviourComScreenControl::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  return false;
}

bool ccBehaviourComScreenControl::InitEntity (iSector* sector,
	iKeyValuePair* kvp)
{
  if (!ccBehaviourBase::InitEntity (sector, kvp))
    return false;

  // Find the screen meshes in the com center.
  csRef<iEngine> engine = CS_QUERY_REGISTRY (object_reg, iEngine);

  screen1 = engine->FindMeshObject ("ScreenOne");
  if (!screen1)
    return bl->GetApplication ()->ReportError ("Can't find mesh 'ScreenOne'!");
  screen2 = engine->FindMeshObject ("ScreenTwo");
  if (!screen2)
    return bl->GetApplication ()->ReportError ("Can't find mesh 'ScreenTwo'!");
  screen3 = engine->FindMeshObject ("ScreenThree");
  if (!screen3)
    return bl->GetApplication ()->ReportError ("Can't find mesh 'ScreenThree'!");
  screen4 = engine->FindMeshObject ("ScreenFour");
  if (!screen4)
    return bl->GetApplication ()->ReportError ("Can't find mesh 'ScreenFour'!");
  screen5 = engine->FindMeshObject ("ScreenFive");
  if (!screen5)
    return bl->GetApplication ()->ReportError ("Can't find mesh 'ScreenFive'!");

  // Set the material to the static animation.
  // @@@ TODO: make this a function in our application, finding and loading
  // textures is common enough.
  csRef<iLoader> loader = CS_QUERY_REGISTRY (object_reg, iLoader);
  csRef<iThingState> thingstate;
  csRef<iThingFactoryState> fstate;
  iMaterialWrapper* material;
  iMaterialWrapper* material_static = engine->FindMaterial ("anim_scr_static");
  if (!material_static)
    return bl->GetApplication ()->ReportError ("Can't find scr_static.mng!");
  iMaterialWrapper* material_bootup = engine->FindMaterial ("anim_scr_bootup");
  if (!material_bootup)
    return bl->GetApplication ()->ReportError ("Can't find scr_bootup.mng!");
  iMaterialWrapper* material_graph = engine->FindMaterial ("anim_scr_graph");
  if (!material_graph)
    return bl->GetApplication ()->ReportError ("Can't find scr_graph.mng!");
  iMaterialWrapper* material_sending = engine->FindMaterial ("anim_scr_sending");
  if (!material_sending)
    return bl->GetApplication ()->ReportError ("Can't find scr_sending.mng!");

  thingstate = SCF_QUERY_INTERFACE (screen1->GetMeshObject (), iThingState);
  fstate = SCF_QUERY_INTERFACE (screen1->GetMeshObject ()->GetFactory (),
  	iThingFactoryState);
  material = fstate->GetPolygonMaterial (0);
  thingstate->ReplaceMaterial (material, material_static);

  thingstate = SCF_QUERY_INTERFACE (screen2->GetMeshObject (), iThingState);
  fstate = SCF_QUERY_INTERFACE (screen2->GetMeshObject ()->GetFactory (),
  	iThingFactoryState);
  material = fstate->GetPolygonMaterial (0);
  thingstate->ReplaceMaterial (material, material_bootup);

  thingstate = SCF_QUERY_INTERFACE (screen3->GetMeshObject (), iThingState);
  fstate = SCF_QUERY_INTERFACE (screen3->GetMeshObject ()->GetFactory (),
  	iThingFactoryState);
  material = fstate->GetPolygonMaterial (0);
  thingstate->ReplaceMaterial (material, material_graph);

  thingstate = SCF_QUERY_INTERFACE (screen4->GetMeshObject (), iThingState);
  fstate = SCF_QUERY_INTERFACE (screen4->GetMeshObject ()->GetFactory (),
  	iThingFactoryState);
  material = fstate->GetPolygonMaterial (0);
  thingstate->ReplaceMaterial (material, material_static);

  thingstate = SCF_QUERY_INTERFACE (screen5->GetMeshObject (), iThingState);
  fstate = SCF_QUERY_INTERFACE (screen5->GetMeshObject ()->GetFactory (),
  	iThingFactoryState);
  material = fstate->GetPolygonMaterial (0);
  thingstate->ReplaceMaterial (material, material_sending);

  return true;
}

