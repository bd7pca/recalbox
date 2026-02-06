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

 bool Collection::CreateCollection(String name)
{
  // Vérifier si la collection existe déjà
  for (auto& collection : GetCollections()) {
    if (collection->FullName() == name)
      return false;
  }

  // Charger le fichier XML principal
  XmlDocument document;
  Path xmlFilePath("/recalbox/share/collections/collections.xml");

  // Si le fichier n'existe pas, créer un nouveau document
  XmlResult result = document.load_file(xmlFilePath.ToString().c_str());

  XmlNode collections;
  if (!result) {
    // Créer la structure de base si le fichier n'existe pas
    collections = document.append_child("collections");
  } else {
    collections = document.child("collections");
    if (collections == nullptr) {
      collections = document.append_child("collections");
    }
  }

  // Créer un nouveau nœud collection
  XmlNode newCollection = collections.append_child("collection");

  // Ajouter les attributs/éléments nécessaires
  // Adaptez selon votre structure XML
  newCollection.append_attribute("identifier").set_value(name.c_str());
  newCollection.append_attribute("fullname").set_value(name.c_str());
  // Ajoutez d'autres attributs selon votre besoin, par exemple:
  // newCollection.append_attribute("id").set_value(generateId().c_str());

  // Sauvegarder le fichier
  bool saved = document.save_file(xmlFilePath.ToString().c_str());

  if (!saved) {
    LOG(LogError) << "[CreateCollection] Could not save " << xmlFilePath.ToString() << " file!";
    return false;
  }

  return true;
}

bool Collection::DeleteCollection(const String& collectionName)
{
    // Charger le fichier XML
    XmlDocument document;
    Path xmlFilePath("/recalbox/share/collections/collections.xml");

    XmlResult result = document.load_file(xmlFilePath.ToString().c_str());
    if (!result) {
        LOG(LogError) << "[DeleteCollection] Could not load " << xmlFilePath.ToString() << " file!";
        return false;
    }

    // Trouver le nœud collections
    XmlNode collections = document.child("collections");
    if (collections == nullptr) {
        LOG(LogError) << "[DeleteCollection] No collections node found!";
        return false;
    }

    // Chercher la collection par son identifier ou fullname
    XmlNode targetCollection ;
    for (XmlNode collectionNode : collections.children("collection")) {
        XmlAttribute identifier = collectionNode.attribute("identifier");
        XmlAttribute fullname = collectionNode.attribute("fullname");

        if ((identifier && String(identifier.value()) == collectionName) ||
            (fullname && String(fullname.value()) == collectionName)) {
            targetCollection = collectionNode;
            break;
            }
    }

    if (targetCollection == nullptr) {
        LOG(LogWarning) << "[DeleteCollection] Collection '" << collectionName << "' not found!";
        return false;
    }

    // Supprimer la collection
    collections.remove_child(targetCollection);

    // Sauvegarder le fichier
    if (!document.save_file(xmlFilePath.ToString().c_str())) {
        LOG(LogError) << "[DeleteCollection] Could not save " << xmlFilePath.ToString() << " file!";
        return false;
    }

    LOG(LogInfo) << "[DeleteCollection] Collection '" << collectionName << "' deleted successfully";
    return true;
}
bool Collection::ToogleToCollection(const String& collectionName, const Path& gameRomPath)
{
    if (IsGameInCollection(collectionName, gameRomPath))
    {
        RemoveFromCollection(collectionName, gameRomPath);
        return false;
    }

    AddToCollection(collectionName, gameRomPath);

    return false;
}

bool Collection::IsGameInCollection(const String& collectionName, const Path& gameRomPath)
{
    for (auto& collection: GetCollections())
    {
        if (collection->FullName() != collectionName)
            continue;
        if (collection->Games().Empty())
            return false;
        for (auto& game: collection->Games())
        {
            if (gameRomPath == game->mPath)
                return true;
        }
    }
    return false;
}


bool Collection::AddToCollection(const String& collectionName, const Path& gameRomPath)
{
    // Charger le fichier XML
    XmlDocument document;
  Path xmlFilePath("/recalbox/share/collections/collections.xml");

    XmlResult result = document.load_file(xmlFilePath.ToString().c_str());
    if (!result) {
        LOG(LogError) << "[AddToCollection] Could not load " << xmlFilePath.ToString() << " file!";
        return false;
    }

    // Trouver le nœud collections
    XmlNode collections = document.child("collections");
    if (collections == nullptr) {
        LOG(LogError) << "[AddToCollection] No collections node found!";
        return false;
    }

    // Chercher la collection par son identifier ou fullname
    XmlNode targetCollection;
    for (XmlNode collectionNode : collections.children("collection")) {
        XmlAttribute identifier = collectionNode.attribute("identifier");
        XmlAttribute fullname = collectionNode.attribute("fullname");

        if ((identifier && String(identifier.value()) == collectionName) ||
            (fullname && String(fullname.value()) == collectionName)) {
            targetCollection = collectionNode;
            break;
        }
    }

    if (targetCollection == nullptr) {
        LOG(LogError) << "[AddToCollection] Collection '" << collectionName << "' not found!";
        return false;
    }

    // Chercher ou créer le nœud <games>
    XmlNode gamesNode = targetCollection.child("games");
    if (gamesNode == nullptr) {
        gamesNode = targetCollection.append_child("games");
    }

    // Vérifier si le path existe déjà (éviter les doublons)
    String pathStr = gameRomPath.ToString();
    for (XmlNode pathNode : gamesNode.children("path")) {
        if (pathNode.text().get() == pathStr) {
            LOG(LogWarning) << "[AddToCollection] Path already exists in collection: " << pathStr;
            return false; // ou return true si vous voulez ignorer silencieusement
        }
    }

    // Ajouter le nouveau path
    XmlNode newPath = gamesNode.append_child("path");
    newPath.text().set(pathStr.c_str());

    // Sauvegarder le fichier
    if (!document.save_file(xmlFilePath.ToString().c_str())) {
        LOG(LogError) << "[AddToCollection] Could not save " << xmlFilePath.ToString() << " file!";
        return false;
    }

    return true;
}

bool Collection::RemoveFromCollection(const String& collectionName, const Path& gameRomPath)
{
    // Charger le fichier XML
    XmlDocument document;
    Path xmlFilePath("/recalbox/share/collections/collections.xml");

    XmlResult result = document.load_file(xmlFilePath.ToString().c_str());
    if (!result) {
        LOG(LogError) << "[RemoveFromCollection] Could not load " << xmlFilePath.ToString() << " file!";
        return false;
    }

    // Trouver le nœud collections
    XmlNode collections = document.child("collections");
    if (collections == nullptr) {
        LOG(LogError) << "[RemoveFromCollection] No collections node found!";
        return false;
    }

    // Chercher la collection par son identifier ou fullname
    XmlNode targetCollection;
    for (XmlNode collectionNode : collections.children("collection")) {
        XmlAttribute identifier = collectionNode.attribute("identifier");
        XmlAttribute fullname = collectionNode.attribute("fullname");

        if ((identifier && String(identifier.value()) == collectionName) ||
            (fullname && String(fullname.value()) == collectionName)) {
            targetCollection = collectionNode;
            break;
        }
    }

    if (targetCollection == nullptr) {
        LOG(LogError) << "[RemoveFromCollection] Collection '" << collectionName << "' not found!";
        return false;
    }

    // Chercher le nœud <games>
    XmlNode gamesNode = targetCollection.child("games");
    if (gamesNode == nullptr) {
        LOG(LogWarning) << "[RemoveFromCollection] No games node in collection '" << collectionName << "'";
        return false;
    }

    // Chercher et supprimer le path
    String pathStr = gameRomPath.ToString();
    bool found = false;

    for (XmlNode pathNode : gamesNode.children("path")) {
        if (String(pathNode.text().get()) == pathStr) {
            gamesNode.remove_child(pathNode);
            found = true;
            break;
        }
    }

    if (!found) {
        LOG(LogWarning) << "[RemoveFromCollection] Path not found in collection: " << pathStr;
        return false;
    }

    // Sauvegarder le fichier
    if (!document.save_file(xmlFilePath.ToString().c_str())) {
        LOG(LogError) << "[RemoveFromCollection] Could not save " << xmlFilePath.ToString() << " file!";
        return false;
    }

    return true;
}
