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

#ifndef __CC_APPLICATION__
#define __CC_APPLICATION__

// CS Includes
#include "csutil/ref.h"
#include "csutil/weakref.h"
#include "csutil/csbaseeventh.h"
#include "csutil/csstring.h"
#include "csutil/refarr.h"
#include "cstool/csapplicationframework.h"

#include "ivideo/graph3d.h"
#include "imap/loader.h"

// CEL Includes
#include "physicallayer/entity.h"
#include "physicallayer/pl.h"
#include "behaviourlayer/bl.h"
#include "propclass/zone.h"

struct iObjectRegistry;
struct iEvent;
struct iVFS;
struct iEngine;
struct iLoader;
struct iGraphics3D;
struct iCelPlLayer;
struct iCelBlLayer;
struct iCelEntity;
struct iCelRegion;
struct iEntityLoader;
struct iKeyValuePair;
struct iMouseDriver;
struct iCollideSystem;
struct iPcCamera;
struct iPcCommandInput;

/**
 * This is the main class of the Crystal Core project. It contains the
 * basic initialization code and the main event handler.
 */
class CrystalCore : public csApplicationFramework,
		    public csBaseEventHandler
{
private:
  csRef<iGraphics3D> g3d;

  virtual void FinishFrame ();

public:
  CrystalCore ();
  virtual ~CrystalCore ();
  void Exit ();
  virtual void OnExit ();
  virtual bool OnInitialize (int argc, char* argv[]);
  virtual bool Application ();
};

#endif

