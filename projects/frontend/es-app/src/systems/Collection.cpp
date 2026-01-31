//
// Created by gugue_u on 11/04/2025.
//


#include "Collection.h"


/*<collections>
  <collection identifier="zelda" fullname="zelda">
    <filters>
      <nameFilter>zelda,link</nameFilter>
    </filters>
  </collection>

  <collection identifier="sailormoon" fullname="sailor moon">
    <filters>
      <nameFilter>sailor moon</nameFilter>
    </filters>
  </collection>
  <collection identifier="dragonball" fullname="dragonball">
    <filters>
      <nameFilter>dragon ball</nameFilter>
      <regionFilter>jp</regionFilter>
    </filters>
    <games>
      <path></path>
    </games>
  </collection>
</collections>*/

Collection::Collection(XmlNode& collection)
{
  if (collection == nullptr)
    return;

  mIdentifier = Xml::AttributeAsString(collection, "identifier", "");
  mFullName = Xml::AttributeAsString(collection, "fullname", "");

  XmlNode filters = collection.child("filters");
  mNameFilter = Xml::AsString(filters, "nameFilter", String::Empty);
  mLicenceFilter = Xml::AsString(filters, "licenceFilter", String::Empty);
  mDescriptionFilter = Xml::AsString(filters, "descriptionFilter", String::Empty);
  mPlatformFilter = Xml::AsString(filters, "platformFilter", String::Empty);
  mRegionFilter = Xml::AsString(filters, "regionFilter", String::Empty);
  mSort = FileSorts::Sorts::SystemAscending;


    XmlNode games = collection.child("games");
    for (XmlNode pathNode: games.children("path"))
    {
     // String system = Xml::AsString(game, "system", String::Empty);
      const String path = pathNode.text().as_string();


      mGames.Add(new Game( path));
    }



  for(auto& plateform : mPlatformFilter.Split(','))
    mSystemLists[plateform];

  { LOG(LogDebug) << "[Collection] Load collection: " << mFullName; }
}

bool Collection::ApplyFilter(const FileData& file)
{

  for (auto& game : mGames)
  {
    if (file.RomPath().ToString() == game->mPath)
      return true;
  }


  bool nameMatch = false;
  bool licenceMatch = false;
  bool descMatch = false;
  bool platformMatch = false;
  bool regionMatch = false;

  if (!mNameFilter.empty())
    for(auto& name : mNameFilter.Split(','))
      if(file.Name().ToLowerCase().Contains(name.ToLowerCase()))
        return true;

  if(!mLicenceFilter.empty() && !file.Metadata().Licences().empty())
  for(auto& licenceFilter : mLicenceFilter.Split(','))
    for (auto& gameLicence : file.Metadata().Licences().Split('|'))
    if(String(gameLicence).ToLowerCase().ToTrim().Contains(licenceFilter.ToLowerCase().ToTrim()))
      return  true;

//  if(mLicenceFilter == String::Empty) licenceMatch = true;
//
//
//  for(auto& desc : mDescriptionFilter.Split(','))
//    if(file.Metadata().Description().ToLowerCase().Contains((desc.ToLowerCase())))
//      descMatch = true;
//  if(mDescriptionFilter == String::Empty) descMatch = true;
//
//
//  for(auto& platform : mPlatformFilter.Split((',')))
//    if (file.System().Name().ToLowerCase().Contains(platform.ToLowerCase()))
//      platformMatch = true;
//
//  if(mPlatformFilter == String::Empty) platformMatch = true;

//  for(auto& region : String::Split(mRegionFilter, ','))
//  {
//    Regions::GameRegions f = Regions::ExtractRegionsFromFileName(Path(file.FilePath()));
//    Regions::GameRegions c = Regions::DeserializeRegion(region);
//
//    if( c == f)
//      regionMatch = true;
//  }

//  if(mRegionFilter == String::Empty) regionMatch = true;
  return false;
}


Collection::CollectionList Collection::GetCollections()
{
  Collection::CollectionList collectionList;
  {
    for (Path& file: Path(sXmlPath).GetDirectoryContent())
    {
      XmlDocument document;
      const String& xlsPath = file.ToString();
      XmlResult result = document.load_file(xlsPath.c_str());
      if (!result)
      {
        { LOG(LogError) << "[SearchCollection] Could not parse " << xlsPath << " file!"; }
      }

      XmlNode collections = document.child("collections");

      if (collections != nullptr)
      {
        for (XmlNode& collectionNode: collections.children("collection"))
        {
          auto*  collection =  new Collection(collectionNode);
          collectionList.Add(collection);
        }
      }
    }
  }

  return collectionList;
}
