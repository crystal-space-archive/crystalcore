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

#include "cstool/initapp.h"

#include "application.h"

CS_IMPLEMENT_APPLICATION

int main (int argc, char** argv)
{
  // First we setup the Crystal Space core system. The call to
  // CreateEnvironment will setup the configuration manager, event queue,
  // object registry, and a lot more. As the final end result it will return
  // the pointer to the only global object in Crystal Space and that is the
  // object registry. The object registry is very important and you should
  // store it somewhere in your main application class.
  iObjectRegistry* object_reg = csInitializer::CreateEnvironment (argc, argv);
  if (!object_reg)
  {
    // This is very unlikely!
    fprintf (stderr,
    	"Something bad has happened! We couldn't setup our system!\n");
    return 1;
  }

  // Now create our main application class which will do the basic
  // initialization and event handling for the entire game. We pass along
  // the object registry so it can store it there.
  CrystalCore* cc = new CrystalCore (object_reg);

  if (cc->Initialize ())
  {
    // This is temporary. In the future we will start levels from within
    // a game menu. But we don't have a menu system yet.
    // @@@ Don't use /this either! Temporary code!!!
    if (!cc->StartLevel ("testlevel", "/this/data/testlevel"))
    {
      delete cc;
      return 3;
    }
  
    // Initialization succeeded. We now start our main event loop.
    cc->Start ();
  }
  else
  {
    // Failure!
    delete cc;
    return 2;
  }

  delete cc;

  // Now destroy everything.
  csInitializer::DestroyApplication (object_reg);
  
  return 0;
}
