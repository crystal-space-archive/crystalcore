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
#include "iutil/cfgmgr.h"

// CEL Includes

// CC Includes
#include "startscreen.h"

bool ccStartScreen::Activate ()
{
  const char* level = cc->GetAppCfg ()->GetStr ("CrystalCore.StartMenuLevel");
  const char* levelfile = cc->GetAppCfg ()->GetStr (
      "CrystalCore.StartMenuLevelFile");
  if (!cc->AddLevel (level, levelfile, "menu_level", "cc_level",
  	CEL_ZONE_LOADALL))
    return cc->ReportError ("Could not open level '%s'!", level);

  return true;
}

void ccStartScreen::Deactivate ()
{
  cc->StopLevels ();
}

