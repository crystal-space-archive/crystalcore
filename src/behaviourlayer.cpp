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
    along with Foobar; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#include <config.h>

// CC Includes
#include "behaviourlayer.h"

SCF_IMPLEMENT_IBASE (ccBehaviourLayer)
  SCF_IMPLEMENTS_INTERFACE (iCelBlLayer)
SCF_IMPLEMENT_IBASE_END

ccBehaviourLayer::ccBehaviourLayer ()
{
  SCF_CONSTRUCT_IBASE (0);
}

ccBehaviourLayer::~ccBehaviourLayer ()
{
  SCF_DESTRUCT_IBASE ();
}

iCelBehaviour* ccBehaviourLayer::CreateBehaviour (iCelEntity* entity,
	const char* name)
{
  return 0;
}

