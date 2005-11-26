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
#include "iutil/cmdline.h"
#include "iutil/cfgmgr.h"

// CEL Includes

// CC Includes
#include "gamescreen.h"

bool ccGameScreen::Activate ()
{
  // This is temporary. In the future we will start levels from within
  // a game menu. But we don't have a menu system yet.
  // First we check if there is a level file given on the commandline. If
  // yes then we use that. Otherwise we use the level file as given
  // in the 'CrystalCore.DefaultLevel' config. Note that the default level
  // is a directory in which we will try to find 'level.xml'.
  csRef<iCommandLineParser> cmdline = CS_QUERY_REGISTRY (
      	cc->GetObjectRegistry (),
  	iCommandLineParser);
  const char* level;
  if (!(level = cmdline->GetName ()))
    level = cc->GetAppCfg ()->GetStr ("CrystalCore.DefaultLevel");
  if (!cc->StartLevel (level))
    return cc->ReportError ("Could not open level '%s'!", level);

  // Create our player.
  if (!cc->CreatePlayer (
  	cc->GetAppCfg ()->GetStr ("CrystalCore.Player.Name"),
	cc->GetAppCfg ()->GetStr ("CrystalCore.Player.Config")))
    return cc->ReportError ("Could not create our hero!");
  return true;
}

void ccGameScreen::Deactivate ()
{
}

