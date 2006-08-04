/*
    Copyright (C) 2004-2006 by Jorrit Tyberghein
    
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
#include "iutil/vfs.h"
#include "cstool/initapp.h"
#include "cstool/keyval.h"
#include "csutil/cmdhelp.h"
#include "csutil/event.h"
#include "csutil/cfgacc.h"
#include "csutil/csstring.h"
#include "csutil/syspath.h"
#include "csutil/databuf.h"
#include "cstool/collider.h"

#include "iutil/event.h"
#include "iutil/eventq.h"
#include "iutil/document.h"
#include "iutil/cmdline.h"
#include "iutil/csinput.h"
#include "iutil/plugin.h"
#include "iengine/engine.h"
#include "iengine/sector.h"
#include "iengine/region.h"
#include "iengine/camera.h"
#include "ivideo/fontserv.h"
#include "ivideo/graph3d.h"
#include "igraphic/imageio.h"
#include "ivaria/reporter.h"
#include "ivaria/stdrep.h"
#include "ivaria/collider.h"
#include "isndsys/ss_renderer.h"
#include "isndsys/ss_loader.h"
#include "imap/loader.h"

// CEL Includes
#include "celtool/initapp.h"
#include "celtool/stdparams.h"
#include "physicallayer/persist.h"
#include "physicallayer/propclas.h"
#include "propclass/defcam.h"
#include "propclass/mesh.h"
#include "propclass/input.h"
#include "propclass/linmove.h"
#include "propclass/actormove.h"
#include "propclass/zone.h"
#include "propclass/prop.h"
#include "propclass/timer.h"

// CC Includes
#include "application.h"

//------------------------------------------------------------------------

CrystalCore::CrystalCore () : csApplicationFramework()
{
  SetApplicationName ("crystalcore");
}

CrystalCore::~CrystalCore ()
{
}

void CrystalCore::FinishFrame ()
{
  // Just tell the 3D renderer that everything has been rendered.
  g3d->FinishDraw ();
  g3d->Print (0);
}

bool CrystalCore::OnInitialize (int argc, char* argv[])
{
  // Make sure the commandline has -silent.
  csRef<iCommandLineParser> cmdline = CS_QUERY_REGISTRY (object_reg,
  	iCommandLineParser);
  cmdline->AddOption ("silent", "true");

  // @@@ Don't use /this!
  if (!csInitializer::SetupConfigManager (object_reg, "/this/crystalcore.cfg", 
      GetApplicationName ()))
    return ReportError ("Can't initialize configuration manager!");

  if (!celInitializer::RequestPlugins (object_reg,
  	CS_REQUEST_VFS, CS_REQUEST_END))
    return ReportError ("Can't initialize plugins!");

  csBaseEventHandler::Initialize(GetObjectRegistry());

  if (!RegisterQueue (object_reg, csevAllEvents (object_reg)))
    return ReportError ("Can't setup event handler!");

  return true;
}

void CrystalCore::Exit ()
{
  csRef<iEventQueue> q = CS_QUERY_REGISTRY (object_reg, iEventQueue);
  q->GetEventOutlet ()->Broadcast (csevQuit (object_reg));
}

void CrystalCore::OnExit ()
{
}

bool CrystalCore::Application ()
{
  if (!OpenApplication (object_reg))
    return ReportError ("Error opening system!");

  g3d = CS_QUERY_REGISTRY (object_reg, iGraphics3D);
  if (!g3d)
    return ReportError ("Can't find 3D renderer!");

  csRef<iVFS> vfs = csQueryRegistry<iVFS> (object_reg);
  csRef<iLoader> loader = csQueryRegistry<iLoader> (object_reg);
  // @@@ Don't use /this!
  const char* leveldir = "/this/data";
  const char* gamemgrfile = "gamemanager.xml";
  if (!vfs->ChDirAuto (leveldir, 0, 0, gamemgrfile))
    return false;
  if (!loader->LoadMapFile (gamemgrfile, false))
    return false;

  Run ();

  return true;
}

