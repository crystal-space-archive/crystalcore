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

#ifndef __CC_BE_WEAPONEFFECT__
#define __CC_BE_WEAPONEFFECT__

// CC Includes
#include "be_base.h"

class ccBehaviourLayer;
struct iPcMesh;

SCF_VERSION (iCCBehaviourWeaponEffect, 0, 0, 1);

/**
 * This interface is implemented by all weapon effect behaviours.
 */
struct iCCBehaviourWeaponEffect : public iBase
{
  /**
   * Initialize our weapon effect. The 'pcmesh' parameter is the
   * origin of the effect (usually the weapon entity our the actor
   * entity).
   * \param pcmesh is the initiator (weapon) mesh.
   * \param target is the position of the target we want to hit.
   */
  virtual bool InitEffect (iPcMesh* pcmesh, const csVector3& target) = 0;

  /**
   * Stop the weapon effect in case it is one that has a duration.
   */
  virtual void StopEffect () = 0;
};

/**
 * This is the main behaviour for a weapon effect.
 */
class ccBehaviourWeaponEffect :
	public ccBehaviourBase,
	public iCCBehaviourWeaponEffect
{
private:
  // Here we remember all id's that we need for handling messages
  // in this behaviour.
  //csStringID id_pckeyinput_cammode1;

public:
  // Constructor.
  ccBehaviourWeaponEffect (ccBehaviourLayer* bl, iCelEntity* entity);
  // Destructor.
  virtual ~ccBehaviourWeaponEffect ();

  SCF_DECLARE_IBASE_EXT (ccBehaviourBase);

  //------------------------------------------------------------------------
  // For iCCBehaviour
  //------------------------------------------------------------------------
  virtual bool InitEntity (iSector* sector, iKeyValuePair* kvp);

  //------------------------------------------------------------------------
  // For iCCBehaviourWeaponEffect
  //------------------------------------------------------------------------
  virtual bool InitEffect (iPcMesh* pcmesh, const csVector3& target);
  virtual void StopEffect ();
};

#endif

