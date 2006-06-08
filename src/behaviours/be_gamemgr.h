/*
    Copyright (C) 2004-2006 by Jorrit Tyberghein
    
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

#ifndef __CC_BE_GAMEMANAGER__
#define __CC_BE_GAMEMANAGER__

// CC Includes
#include "be_base.h"

struct iCelRegion;
class ccBehaviourLayer;
class celVariableParameterBlock;

/**
 * This is the behaviour for the game manager.
 */
class ccBehaviourGameManager : public ccBehaviourBase
{
private:
  // Here we remember all id's that we need for handling messages
  // in this behaviour.
  csStringID id_cc_startgame;
  csStringID id_cc_starttest;
  csStringID id_cc_exitgame;
  csStringID id_cc_exit;
  csStringID id_cc_areadamage;
  csStringID id_cc_explosion;
  csStringID id_damage_amount;
  csStringID id_damage_source;
  csStringID id_damage_sector;
  csStringID id_damage_position;
  csStringID id_damage_type;

  // For sending damage messages.
  celVariableParameterBlock* msg_params;

  // Explosion number to generate unique explosion entity names.
  int explosion_number;

  // Do area damage.
  void AreaDamage (iCelParameterBlock* params);
  // Do an explosion.
  void DoExplosion (iCelParameterBlock* params);

public:
  // Constructor.
  ccBehaviourGameManager (ccBehaviourLayer* bl, iCelEntity* entity);
  // Destructor.
  virtual ~ccBehaviourGameManager ();

  virtual const char* GetName () const { return "cc_gamemanager"; }
  virtual bool SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg);
};

#endif

