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

#ifndef __CC_BE_PLAYER__
#define __CC_BE_PLAYER__

// CC Includes
#include "be_base.h"

class ccBehaviourLayer;
struct iPcLinearMovement;

/**
 * This is the main behaviour for a player.
 */
class ccBehaviourPlayer : public ccBehaviourBase
{
private:
  // Here we remember all id's that we need for handling messages
  // in this behaviour.
  csStringID id_pckeyinput_forward1;
  csStringID id_pckeyinput_forward0;

  csRef<iPcLinearMovement> pclinmove;

  iPcLinearMovement* GetLinMove ();

public:
  // Constructor.
  ccBehaviourPlayer (ccBehaviourLayer* bl, iCelEntity* entity);
  // Destructor.
  virtual ~ccBehaviourPlayer ();

  virtual const char* GetName () const { return "cc_player"; }
  virtual bool SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg);
};

#endif

