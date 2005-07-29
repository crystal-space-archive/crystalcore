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

// CC Includes
#include "be_base.h"
#include "../application.h"

CS_LEAKGUARD_IMPLEMENT (ccBehaviourBase);

SCF_IMPLEMENT_IBASE (ccBehaviourBase)
  SCF_IMPLEMENTS_INTERFACE (iCelBehaviour)
  SCF_IMPLEMENTS_INTERFACE (iCCBehaviour)
SCF_IMPLEMENT_IBASE_END

ccBehaviourBase::ccBehaviourBase (ccBehaviourLayer* bl, iCelEntity* entity)
{
  SCF_CONSTRUCT_IBASE (0);
  ccBehaviourBase::bl = bl;
  pl = bl->GetApplication ()->GetPL ();
  ccBehaviourBase::entity = entity;
  object_reg = bl->GetApplication ()->GetObjectRegistry ();
}

ccBehaviourBase::~ccBehaviourBase ()
{
  SCF_DESTRUCT_IBASE ();
}

bool ccBehaviourBase::InitEntity (iSector* /*sector*/, iKeyValuePair* /*kvp*/)
{
  return true;
}

bool ccBehaviourBase::SendMessage (const char* msg_id,
	iCelPropertyClass* pc,
  	celData& ret, iCelParameterBlock* params, ...)
{
  va_list arg;
  va_start (arg, params);
  bool rc = SendMessageV (msg_id, pc, ret, params, arg);
  va_end (arg);
  return rc;
}

bool ccBehaviourBase::SendMessageV (const char* msg_id,
	iCelPropertyClass* /*pc*/,
  	celData& ret, iCelParameterBlock* params, va_list arg)
{
  csStringID id = pl->FetchStringID (msg_id);
  return SendMessage (id, ret, params, arg);
}

bool ccBehaviourBase::SendMessage (csStringID,
  	celData&, iCelParameterBlock*, va_list)
{
  return false;
}

