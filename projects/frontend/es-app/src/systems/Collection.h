//
// Created by gugue_u on 11/04/25.
//

#pragma once

#include <games/IFilter.h>
#include "SystemData.h"

class Collection : public IFilter
{
  struct Game
  {
    String mPath;
  };

  public:
    typedef Array<Collection*> CollectionList;
    typedef Array<Game*> GameList;

    //! Constructor
    Collection(XmlNode& collection);

    //! Xml path
    static constexpr const char* sXmlFilePath = "/recalbox/share/collections/collections.xml";
    static constexpr const char* sStatic = "static";
    static constexpr const char* sDynamic = "dynamic";
    static constexpr const char* sSystemCollection = "Collections";

    bool ContainsSystem(const SystemData& system) const
    {
      return mSystemLists.empty() ||  mSystemLists.contains(system.Name());
    }

    [[nodiscard]] String Identifier() const { return mIdentifier; }

    [[nodiscard]] String FullName() const { return mFullName; }

    [[nodiscard]] String NameFilter() const { return  mNameFilter; }

    [[nodiscard]] String DescriptionFilter() const { return mDescriptionFilter; }

    [[nodiscard]] String PlatformFilter() const { return mPlatformFilter; }

    [[nodiscard]] String EditorFilter() const { return  mEditorFilter; }

    [[nodiscard]] String RegionFilter() const { return mRegionFilter; }

    [[nodiscard]] FileSorts::Sorts Sort() const { return mSort; }

    [[nodiscard]] GameList Games() const { return mGames; }

    static CollectionList GetCollections();

    static bool CreateCollection(String name);
    static bool DeleteCollection(const String& collectionName);
    static bool ToogleToCollection(const String& collectionName, const Path& gameRomPath);
    static bool IsGameInCollection(const String& collectionName, const Path& gameRomPath);

  static bool AddToCollection(const String& collectionName, const Path& gameRomPath);
    static bool RemoveFromCollection(const String& collectionName, const Path& gameRomPath);

private:

    String mIdentifier;
    String mFullName;
    String mType = sStatic;
    String mNameFilter;
    String mLicenceFilter;
    String mDescriptionFilter;
    String mPlatformFilter;
    String mEditorFilter;
    String mRegionFilter;
    FileSorts::Sorts mSort;

    GameList  mGames;

    //! All game list
    HashMap<String, HashSet<String>> mSystemLists;

    /*
     * IFilter implementation
     */

    //! Return true if the given FileGata math a game in the current database system
    bool ApplyFilter(const FileData& file) override;
};
