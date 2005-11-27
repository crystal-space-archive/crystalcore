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

// CEL Includes
#include "physicallayer/entity.h"
#include "behaviourlayer/behave.h"

// CC Includes
#include "application.h"
#include "behaviourlayer.h"
#include "behaviours/be_level.h"
#include "behaviours/be_player.h"
#include "behaviours/be_creature.h"
#include "behaviours/be_laserbeam.h"
#include "behaviours/be_teleport.h"
#include "behaviours/be_comscreenctrl.h"
#include "behaviours/be_gamemgr.h"

CS_LEAKGUARD_IMPLEMENT (ccBehaviourLayer);

SCF_IMPLEMENT_IBASE (ccBehaviourLayer)
  SCF_IMPLEMENTS_INTERFACE (iCelBlLayer)
SCF_IMPLEMENT_IBASE_END

ccBehaviourLayer::ccBehaviourLayer (CrystalCore* app)
{
  SCF_CONSTRUCT_IBASE (0);
  ccBehaviourLayer::app = app;
}

ccBehaviourLayer::~ccBehaviourLayer ()
{
  SCF_DESTRUCT_IBASE ();
}

iCelBehaviour* ccBehaviourLayer::CreateBehaviour (iCelEntity* entity,
	const char* name)
{
  iCelBehaviour* behave = 0;

  // @@@ This is slow! We need to use a string set here!
  if (!strcmp (name, "cc_level"))
    behave = new ccBehaviourLevel (this, entity);
  else if (!strcmp (name, "cc_player"))
    behave = new ccBehaviourPlayer (this, entity);
  else if (!strcmp (name, "cc_creature"))
    behave = new ccBehaviourCreature (this, entity);
  else if (!strcmp (name, "cc_base"))
    behave = new ccBehaviourBase (this, entity);
  else if (!strcmp (name, "cc_laserbeam"))
    behave = new ccBehaviourLaserBeam (this, entity);
  else if (!strcmp (name, "cc_teleport"))
    behave = new ccBehaviourTeleport (this, entity);
  else if (!strcmp (name, "cc_comscreenctrl"))
    behave = new ccBehaviourComScreenControl (this, entity);
  else if (!strcmp (name, "cc_gamemanager"))
    behave = new ccBehaviourGameManager (this, entity);

  if (behave)
  {
    entity->SetBehaviour (behave);
    // There is now a reference in the entity. We destroy
    // our own reference here.
    behave->DecRef ();
  }
  else
  {
    app->ReportError ("Can't find behaviour '%s'!", name);
  }

  return behave;
}

