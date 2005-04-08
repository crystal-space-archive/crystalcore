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

#ifndef __CC_BE_BASE__
#define __CC_BE_BASE__

// CS Includes
#include "csutil/leakguard.h"

// CEL Includes
#include "behaviourlayer/behave.h"

// CC Includes
#include "../behaviourlayer.h"

class ccBehaviourLayer;
struct iCelPlLayer;
struct iKeyValuePair;
struct iSector;
struct iObjectRegistry;


SCF_VERSION (iCCBehaviour, 0, 0, 1);

/**
 * This interface contains the Crystal Core specific behaviour stuff.
 * ccBehaviourBase implements this.
 */
struct iCCBehaviour : public iBase
{
  /**
   * Initialize our entity. This is called immediatelly after creating
   * an entity from the map file. The input is the iKeyValuePair that
   * is in the map file. Default implementation of this function does nothing.
   * Subclasses are supposed to override for their specific functionality.
   * Returns false on failure. Error is already reported then.
   */
  virtual bool InitEntity (iSector* sector, iKeyValuePair* kvp) = 0;
};

/**
 * This is the base behaviour for all entities in Crystal Core.
 * It contains all common functionality for all entities.
 * Instances of this class (or subclasses of this class) are
 * created by ccBehaviourLayer.
 */
class ccBehaviourBase : public iCelBehaviour, public iCCBehaviour
{
protected:
  ccBehaviourLayer* bl;
  iCelPlLayer* pl;
  iObjectRegistry* object_reg;

  // Entity associated with this behaviour.
  iCelEntity* entity;

public:
  CS_LEAKGUARD_DECLARE (ccBehaviourBase);

  // Constructor.
  ccBehaviourBase (ccBehaviourLayer* bl, iCelEntity* entity);
  // Destructor.
  virtual ~ccBehaviourBase ();

  /**
   * This is a specific version of SendMessage() that accepts
   * an integer instead of a csStringID. Subclasses of ccBehaviourBase
   * will only have to override this version. The normal iCelBehaviour
   * versions of SendMessage() are implemented in this class and
   * will redirect to this version.
   */
  virtual bool SendMessage (csStringID msg_id,
  	celData& ret, iCelParameterBlock* params, va_list arg);

  SCF_DECLARE_IBASE;

  //------------------------------------------------------------------------
  // For iCCBehaviour
  //------------------------------------------------------------------------
  /**
   * Initialize our entity. This is called immediatelly after creating
   * an entity from the map file. The input is the iKeyValuePair that
   * is in the map file. Default implementation of this function does nothing.
   * Subclasses are supposed to override for their specific functionality.
   * Returns false on failure. Error is already reported then.
   */
  virtual bool InitEntity (iSector* sector, iKeyValuePair* kvp);

  //------------------------------------------------------------------------
  // For iCelBehaviour
  //------------------------------------------------------------------------
  virtual const char* GetName () const { return "cc_base"; }
  virtual iCelBlLayer* GetBehaviourLayer () const { return bl; }
  virtual bool SendMessage (const char* msg_id,
  	iCelPropertyClass* pc,
  	celData& ret, iCelParameterBlock* params, ...);
  virtual bool SendMessageV (const char* msg_id,
  	iCelPropertyClass* pc,
  	celData& ret, iCelParameterBlock* params, va_list arg);
  virtual void* GetInternalObject () { return 0; }
};

#endif

