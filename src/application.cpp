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

// CS Includes
#include "cstool/initapp.h"
#include "csutil/cmdhelp.h"
#include "csutil/event.h"
#include "iutil/event.h"
#include "iutil/eventq.h"
#include "iengine/engine.h"
#include "ivideo/fontserv.h"
#include "ivideo/graph3d.h"
#include "igraphic/imageio.h"
#include "ivaria/reporter.h"
#include "ivaria/stdrep.h"
#include "ivaria/collider.h"
#include "isound/renderer.h"
#include "isound/loader.h"
#include "imap/loader.h"

// CEL Includes
#include "physicallayer/pl.h"
#include "physicallayer/persist.h"

// CC Includes
#include "application.h"

CrystalCore* cc = 0;

CrystalCore::CrystalCore (iObjectRegistry* object_reg)
{
  CrystalCore::object_reg = object_reg;
  cc = this;
}

CrystalCore::~CrystalCore ()
{
  cc = 0;
}

void CrystalCore::SetupFrame ()
{
  // We let the CEL entity system do this so there is nothing here.
}

void CrystalCore::FinishFrame ()
{
  // Just tell the 3D renderer that everything has been rendered.
  g3d->FinishDraw ();
  g3d->Print (0);
}

bool CrystalCore::HandleEvent (iEvent& ev)
{
  switch (ev.Type)
  {
    case csevBroadcast:
      // We got a broadcast message.
      switch (ev.Command.Code)
      {
        case cscmdProcess:
	  // When this message is called we start a new frame.
	  SetupFrame ();
	  return true;
        case cscmdFinalProcess:
	  // When this message is called we render the frame.
	  FinishFrame ();
	  return true;
      }
      break;
    case csevKeyboard:
      // We got a keyboard event.
      if (csKeyEventHelper::GetEventType (&ev) == csKeyEventTypeDown)
      {
        // The user pressed a key (as opposed to releasing it).
	utf32_char code = csKeyEventHelper::GetCookedCode (&ev);
	if (code == CSKEY_ESC)
	{
	  // The user pressed escape. For now we will simply exit the
	  // application. The proper way to quit a Crystal Space application
	  // is by broadcasting a cscmdQuit event. That will cause the
	  // main runloop to stop. To do that we get the event queue from
	  // the object registry and then post the event.
	  csRef<iEventQueue> q = CS_QUERY_REGISTRY (object_reg, iEventQueue);
	  q->GetEventOutlet ()->Broadcast (cscmdQuit);
	}
      }
      break;
  }

  return false;
}

bool CrystalCore::CrystalCoreEventHandler (iEvent& ev)
{
  if (!cc) return false;
  return cc->HandleEvent (ev);
}

bool CrystalCore::Initialize ()
{
  // Setup config manager sets up an application specific configuration
  // file. In that config file we can add various tweaks and other
  // options for the game.
  //@@@@@if (!csInitializer::SetupConfigManager (object_reg, "/this/crystalcore.cfg"))
  if (!csInitializer::SetupConfigManager (object_reg, 0))
  {
    csReport (object_reg, CS_REPORTER_SEVERITY_ERROR,
    	"crystalcore.initialization",
	"Can't initialize configuration manager!");
    return false;
  }

  // RequestPlugins() will load all plugins we specify. In addition
  // it will also check if there are plugins that need to be loaded
  // from the config system (both the application config and CS or
  // global configs). In addition it also supports specifying plugins
  // on the commandline.
  if (!csInitializer::RequestPlugins (object_reg,
  	CS_REQUEST_VFS,
	CS_REQUEST_OPENGL3D,
	CS_REQUEST_ENGINE,
	CS_REQUEST_FONTSERVER,
	CS_REQUEST_IMAGELOADER,
	CS_REQUEST_LEVELLOADER,
	CS_REQUEST_REPORTER,
	CS_REQUEST_REPORTERLISTENER,
	CS_REQUEST_PLUGIN ("cel.physicallayer", iCelPlLayer),
	CS_REQUEST_PLUGIN ("cel.persistance.classic", iCelPersistance),
	CS_REQUEST_PLUGIN ("crystalspace.collisiondetection.rapid",
		iCollideSystem),
	CS_REQUEST_PLUGIN ("crystalspace.sound.render.software", iSoundRender),
	CS_REQUEST_PLUGIN ("crystalspace.sound.loader.multiplexer",
		iSoundLoader),
	CS_REQUEST_END))
  {
    csReport (object_reg, CS_REPORTER_SEVERITY_ERROR,
    	"crystalcore.initialization",
	"Can't initialize plugins!");
    return false;
  }

  // Now we need to setup an event handler for our application.
  // Crystal Space is fully event-driven. Everything (except for this
  // initialization) happens in an event.
  if (!csInitializer::SetupEventHandler (object_reg, CrystalCoreEventHandler))
  {
    csReport (object_reg, CS_REPORTER_SEVERITY_ERROR,
    	"crystalcore.initialization",
	"Can't setup event handler!");
    return false;
  }

  // Check for commandline help. The only thing this does is give the user
  // the opportunity to add -help to the commandline.
  if (csCommandLineHelper::CheckHelp (object_reg))
  {
    csCommandLineHelper::Help (object_reg);
    return false;
  }

  // Open the main system. This will open all the previously loaded plug-ins.
  // i.e. all windows will be opened.
  if (!csInitializer::OpenApplication (object_reg))
  {
    csReport (object_reg, CS_REPORTER_SEVERITY_ERROR,
    	"crystalcore.initialization",
    	"Error opening system!");
    return false;
  }

  // Now get the pointer to various modules we need. We fetch them
  // from the object registry. The RequestPlugins() call we did earlier
  // registered all loaded plugins with the object registry.
  g3d = CS_QUERY_REGISTRY (object_reg, iGraphics3D);
  if (!g3d)
  {
    csReport (object_reg, CS_REPORTER_SEVERITY_ERROR,
    	"crystalcore.initialization",
    	"Can't find 3D renderer!");
    return false;
  }

  return true;
}

void CrystalCore::Start ()
{
  // This calls the default runloop. This will basically just keep
  // broadcasting process events to keep the game going.
  csDefaultRunLoop (object_reg);
}

