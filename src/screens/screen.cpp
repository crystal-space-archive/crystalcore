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

// CEL Includes

// CC Includes
#include "screen.h"

void ccScreenManager::RegisterScreen (ccScreen* screen)
{
  screens.Put (screen->GetName (), screen);
}

bool ccScreenManager::ActivateScreen (const char* name)
{
  ccScreen* screen = screens.Get (name, 0);
  if (!screen) return false;

  if (current_screen)
    current_screen->Deactivate ();
  current_screen = screen;
  return current_screen->Activate ();
}


