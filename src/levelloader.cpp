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

// CS Includes
#include "iutil/vfs.h"
#include "iutil/document.h"
#include "iutil/cfgmgr.h"

// CEL Includes
#include "propclass/zone.h"

// CC Includes
#include "levelloader.h"

enum
{
  XMLTOKEN_REGION = 1,
  XMLTOKEN_ZONE,
  XMLTOKEN_START,
  XMLTOKEN_NAME,
  XMLTOKEN_MAP,
  XMLTOKEN_MOUNT
};

ccLevelLoader::ccLevelLoader (CrystalCore* cc)
{
  ccLevelLoader::cc = cc;
  xmltokens.Register ("region", XMLTOKEN_REGION);
  xmltokens.Register ("zone", XMLTOKEN_ZONE);
  xmltokens.Register ("start", XMLTOKEN_START);
  xmltokens.Register ("name", XMLTOKEN_NAME);
  xmltokens.Register ("map", XMLTOKEN_MAP);
  xmltokens.Register ("mount", XMLTOKEN_MOUNT);
}

ccLevelLoader::~ccLevelLoader ()
{
}

csPtr<iDocument> ccLevelLoader::LoadXML (const char* file)
{
  csRef<iDocumentSystem> docsys = CS_QUERY_REGISTRY ((iObjectRegistry*)*cc,
  	iDocumentSystem);
  csRef<iDocument> doc = docsys->CreateDocument ();
  // First read the file from vfs.
  csRef<iDataBuffer> buf = cc->GetVFS ()->ReadFile (file);
  if (!buf)
  {
    cc->ReportError ("Couldn't load XML file '%s'!", file);
    return 0;
  }
  // Then parse it.
  const char* error = doc->Parse (buf);
  if (error != 0)
  {
    cc->ReportError ("XML parser error for file '%s': %s!", file, error);
    return 0;
  }
  return csPtr<iDocument> (doc);
}

bool ccLevelLoader::ParseRegion (iDocumentNode* regionnode, iCelRegion* region)
{
  csRef<iDocumentNodeIterator> it = regionnode->GetNodes ();
  while (it->HasNext ())
  {
    csRef<iDocumentNode> child = it->Next ();
    if (child->GetType () != CS_NODE_ELEMENT) continue;
    const char* value = child->GetValue ();
    csStringID id = xmltokens.Request (value);
    switch (id)
    {
      case XMLTOKEN_MAP:
	{
	  const char* file = child->GetAttributeValue ("file");
	  if (!file)
            return cc->ReportError ("'file' attribute is missing for the map!");
	  const char* path = child->GetAttributeValue ("path");
	  iCelMapFile* mapfile = region->CreateMapFile ();
          if (!mapfile)
            return cc->ReportError ("Error creating map '%s'!", file);
	  mapfile->SetPath (path);
	  mapfile->SetFile (file);
	}
        break;
      default:
        return cc->ReportError ("Unknown token '%s' in the region!", value);
    }
  }

  return true;
}

bool ccLevelLoader::ParseZone (iDocumentNode* zonenode, iCelZone* zone,
	iPcZoneManager* zonemgr)
{
  csRef<iDocumentNodeIterator> it = zonenode->GetNodes ();
  while (it->HasNext ())
  {
    csRef<iDocumentNode> child = it->Next ();
    if (child->GetType () != CS_NODE_ELEMENT) continue;
    const char* value = child->GetValue ();
    csStringID id = xmltokens.Request (value);
    switch (id)
    {
      case XMLTOKEN_REGION:
	{
	  const char* regionname = child->GetContentsValue ();
	  if (!regionname)
            return cc->ReportError ("Region name missing for zone!");
          iCelRegion* region = zonemgr->FindRegion (regionname);
          if (!region)
            return cc->ReportError ("Can't find region '%s'!", regionname);
	  zone->LinkRegion (region);
	}
        break;
      default:
        return cc->ReportError ("Unknown token '%s' in the zone!", value);
    }
  }

  return true;
}

bool ccLevelLoader::ParseStart (iDocumentNode* startnode,
	iPcZoneManager* zonemgr)
{
  csRef<iDocumentNodeIterator> it = startnode->GetNodes ();
  while (it->HasNext ())
  {
    csRef<iDocumentNode> child = it->Next ();
    if (child->GetType () != CS_NODE_ELEMENT) continue;
    const char* value = child->GetValue ();
    csStringID id = xmltokens.Request (value);
    switch (id)
    {
      case XMLTOKEN_REGION:
	{
	  const char* regionname = child->GetContentsValue ();
	  if (!regionname)
            return cc->ReportError ("Region name missing for start!");
          iCelRegion* region = zonemgr->FindRegion (regionname);
          if (!region)
            return cc->ReportError ("Can't find region '%s'!", regionname);
	  start_region = regionname;
	}
        break;
      case XMLTOKEN_NAME:
	{
	  const char* startname = child->GetContentsValue ();
	  if (!startname)
            return cc->ReportError ("Name missing for start!");
	  start_name = startname;
	}
        break;
      default:
        return cc->ReportError ("Unknown token '%s' in the start section!",
		value);
    }
  }

  return true;
}

bool ccLevelLoader::ParseLevel (iDocumentNode* levelnode,
	iPcZoneManager* zonemgr)
{
  csRef<iDocumentNodeIterator> it = levelnode->GetNodes ();
  while (it->HasNext ())
  {
    csRef<iDocumentNode> child = it->Next ();
    if (child->GetType () != CS_NODE_ELEMENT) continue;
    const char* value = child->GetValue ();
    csStringID id = xmltokens.Request (value);
    switch (id)
    {
      case XMLTOKEN_MOUNT:
        {
	  const char* vfsname = child->GetAttributeValue ("vfs");
	  const char* realname = child->GetAttributeValue ("real");
	  if (!cc->GetVFS ()->Mount (vfsname, realname))
	    return cc->ReportError ("Error mounting '%s' on '%s'!",
	    	realname, vfsname);
	}
	break;
      case XMLTOKEN_REGION:
	{
	  const char* regionname = child->GetAttributeValue ("name");
	  if (!regionname)
            return cc->ReportError ("Region name missing!");
          iCelRegion* region = zonemgr->CreateRegion (regionname);
          if (!region)
            return cc->ReportError ("Error creating region '%s'!", regionname);
	  if (!ParseRegion (child, region))
	    return false;
	}
        break;
      case XMLTOKEN_ZONE:
        {
	  const char* zonename = child->GetAttributeValue ("name");
	  if (!zonename)
            return cc->ReportError ("Zone name missing!");
          iCelZone* zone = zonemgr->CreateZone (zonename);
          if (!zone)
            return cc->ReportError ("Error creating zone '%s'!", zonename);
	  if (!ParseZone (child, zone, zonemgr))
	    return false;
	}
        break;
      case XMLTOKEN_START:
	if (!ParseStart (child, zonemgr))
	  return false;
        break;
      default:
        return cc->ReportError ("Unknown token '%s' in the level!",
		value);
    }
  }

  return true;
}

iDocumentNode* ccLevelLoader::LoadEntityLoader (const char* entity_type)
{
  iDocumentNode* node = docnodes_hash.Get (entity_type, 0);
  if (node) return node;

  iConfigManager* app_cfg = cc->GetAppCfg ();

  // Now we construct the config name based on entity type.
  // on the playername.
  csString cfgkey = "CrystalCore.Entity.";
  cfgkey += entity_type;

  // Load the document node as specified in config.
  const char* filename = app_cfg->GetStr (cfgkey);
  if (!filename)
  {
    cc->ReportError ("Can't find entity type '%s'!", entity_type);
    return 0;
  }
  csRef<iDocument> doc = LoadXML (filename);
  if (!doc)
  {
    cc->ReportError ("Can't load entity file '%s'!", filename);
    return 0;
  }
  csRef<iDocumentNode> entitynode = doc->GetRoot ()->GetNode ("entity");
  docnodes.Push (entitynode);
  docnodes_hash.Put (entity_type, entitynode);
  return entitynode;
}

