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

#ifndef __CC_LEVELLOADER__
#define __CC_LEVELLOADER__

// CS Includes
#include "csutil/ref.h"
#include "csutil/strhash.h"
#include "csutil/csstring.h"
#include "csutil/refarr.h"
#include "csutil/hash.h"
#include "csutil/hashhandlers.h"

// CC Includes
#include "application.h"

struct iDocumentNode;
struct iPcZoneManager;
struct iCelRegion;
struct iCelZone;
struct iDocumentNode;

/**
 * This class is responsible for parsing the level.xml and setting up
 * the iPcZoneManager property class.
 * This class also maintains a list of document nodes for entity creation.
 */
class ccLevelLoader
{
private:
  CrystalCore* cc;
  csStringHash xmltokens;
  csString start_name;
  csString start_region;

  // Document nodes for creation of entities. The array
  // is used to keep the references to our document nodes. The
  // hash is used for quick finding.
  csRefArray<iDocumentNode> docnodes;
  csHash<iDocumentNode*, csStrKey, csConstCharHashKeyHandler> docnodes_hash;

  bool ParseRegion (iDocumentNode* regionnode, iCelRegion* region);
  bool ParseZone (iDocumentNode* zonenode, iCelZone* zone,
  	iPcZoneManager* zonemgr);
  bool ParseStart (iDocumentNode* startnode,
  	iPcZoneManager* zonemgr);

public:
  /**
   * Initialize.
   */
  ccLevelLoader (CrystalCore* cc);
  ~ccLevelLoader ();

  /**
   * Load an XML document from a file. Returns 0 on failure.
   * Error will be reported already.
   */
  csPtr<iDocument> LoadXML (const char* file);

  /**
   * Parse the given 'level' node and initialize the zone manager
   * with all data. Returns false on error. Error will be reported
   * already.
   */
  bool ParseLevel (iDocumentNode* levelnode, iPcZoneManager* zonemgr);

  /**
   * Return the start region as found in the parsed file. Returns 0 if
   * there was none.
   */
  const csString& GetStartRegion () const { return start_region; }

  /**
   * Return the start name as found in the parsed file. Returns 0 if
   * there was none.
   */
  const csString& GetStartName () const { return start_name; }

  /**
   * Load the entity loader for a given entity type.
   * Returns 0 on failure. Error already reported.
   */
  iDocumentNode* LoadEntityLoader (const char* entity_type);
};

#endif

