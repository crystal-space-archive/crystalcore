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

// CS Includes
#include "csutil/weakref.h"

// CC Includes
#include "be_base.h"

class ccBehaviourLayer;
struct iPcActorMove;
struct iPcDefaultCamera;
struct iPcMesh;

/**
 * This is the main behaviour for a player.
 */
class ccBehaviourPlayer : public ccBehaviourBase
{
private:
  // Here we remember all id's that we need for handling messages
  // in this behaviour.
  csStringID id_pccommandinput_forward1;
  csStringID id_pccommandinput_forward0;
  csStringID id_pccommandinput_backward1;
  csStringID id_pccommandinput_backward0;
  csStringID id_pccommandinput_rotateleft1;
  csStringID id_pccommandinput_rotateleft0;
  csStringID id_pccommandinput_rotateright1;
  csStringID id_pccommandinput_rotateright0;
  csStringID id_pccommandinput_strafeleft1;
  csStringID id_pccommandinput_strafeleft0;
  csStringID id_pccommandinput_straferight1;
  csStringID id_pccommandinput_straferight0;
  csStringID id_pccommandinput_jump1;
  csStringID id_pccommandinput_jump0;
  csStringID id_pccommandinput_center1;
  csStringID id_pccommandinput_lookup1;
  csStringID id_pccommandinput_lookup0;
  csStringID id_pccommandinput_lookdown1;
  csStringID id_pccommandinput_lookdown0;
  csStringID id_pccommandinput_run1;
  csStringID id_pccommandinput_run0;
  csStringID id_pccommandinput_cammode1;
  csStringID id_pccommandinput_fire1;
  csStringID id_pccommandinput_fire0;

  csStringID id_pccommandinput_clip_no;
  csStringID id_pccommandinput_clip_1;
  csStringID id_pccommandinput_clip_2;
  csStringID id_pccommandinput_clip_3;
  csStringID id_pccommandinput_clip_4;

  csStringID id_pccommandinput_teleport1;

  csStringID id_cc_damage;
  csStringID id_damage_amount;
  csStringID id_damage_source;
  csStringID id_damage_sector;
  csStringID id_damage_position;
  csStringID id_damage_type;

  // Weak references to various property classes (weak refs
  // to avoid circular references and thus memory leaks).
  csWeakRef<iPcActorMove> pcactormove;
  iPcActorMove* GetActorMove ();
  csWeakRef<iPcDefaultCamera> pccamera;
  iPcDefaultCamera* GetCamera ();
  csWeakRef<iPcMesh> pcmesh;
  iPcMesh* GetMesh ();

  // Number to generate unique entity names for laser entities.
  int laser_number;

  // Start firing out current weapon.
  void StartFiringWeapon ();
  // Stop firing out current weapon.
  void StopFiringWeapon ();
  // A weak reference to the weapon effect. We clear that as soon as
  // we need to stop firing. It is a weak reference because some weapon
  // effects will go away automatically after a short time. In this case
  // this reference will clear itself so we know we don't have to clear it
  // again.
  csWeakRef<iCelEntity> weapon_effect;

  // Teleport to another map.
  void Teleport ();

  /**
   * Damage the player.
   * Params block should contain an int 'amount' parameter and
   * a vector3 'position'.
   */
  void Damage (iCelParameterBlock* params);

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

