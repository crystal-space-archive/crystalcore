/*
    Copyright (C) 2005 by Jorrit Tyberghein
    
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
#include "be_gamemgr.h"
#include "../screens/screen.h"
#include "../behaviourlayer.h"
#include "../application.h"

ccBehaviourGameManager::ccBehaviourGameManager (
    	ccBehaviourLayer* bl, iCelEntity* entity) :
	ccBehaviourBase (bl, entity)
{
  id_cc_startgame = pl->FetchStringID ("cc_startgame");
  id_cc_exitgame = pl->FetchStringID ("cc_exitgame");
  id_cc_exit = pl->FetchStringID ("cc_exit");
}

ccBehaviourGameManager::~ccBehaviourGameManager ()
{
}

bool ccBehaviourGameManager::SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  CrystalCore* app = bl->GetApplication ();

  if (msg_id == id_cc_startgame)
  {
    printf ("################ Activating Game Screen #################\n");
    fflush (stdout);
    app->GetScreenManager ()->ActivateScreen ("ccGameScreen");
    return true;
  }
  else if (msg_id == id_cc_exitgame)
  {
    printf ("################ Activating Start Screen #################\n");
    fflush (stdout);
    app->GetScreenManager ()->ActivateScreen ("ccStartScreen");
    return true;
  }
  else if (msg_id == id_cc_exit)
  {
    app->Exit ();
    return true;
  }
  return false;
}

