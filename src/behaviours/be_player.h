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
struct iSpriteCal3DState;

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
  csStringID id_pckeyinput_backward1;
  csStringID id_pckeyinput_backward0;
  csStringID id_pckeyinput_rotateleft1;
  csStringID id_pckeyinput_rotateleft0;
  csStringID id_pckeyinput_rotateright1;
  csStringID id_pckeyinput_rotateright0;
  csStringID id_pckeyinput_strafeleft1;
  csStringID id_pckeyinput_strafeleft0;
  csStringID id_pckeyinput_straferight1;
  csStringID id_pckeyinput_straferight0;
  csStringID id_pckeyinput_jump1;
  csStringID id_pckeyinput_jump0;
  csStringID id_pckeyinput_run1;
  csStringID id_pckeyinput_run0;
  csStringID id_pckeyinput_cammode1;

  csRef<iPcLinearMovement> pclinmove;
  iPcLinearMovement* GetLinMove ();

  bool sprcal3d_checked;
  csRef<iSpriteCal3DState> sprcal3d;
  iSpriteCal3DState* GetSprCal3d ();

  // State we keep for movement.
  bool forward;
  bool backward;
  bool straferight;
  bool strafeleft;
  bool rotateright;
  bool rotateleft;
  bool autorun;
  bool running;

  // Handle movement.
  void HandleMovement (bool jump);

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

