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
    String mSystem;
    String mPath;
  };

  public:
    typedef Array<Collection*> CollectionList;
    typedef Array<Game*> GameList;

    //! Constructor
    Collection(XmlNode& collection);

    //! Xml path
    static constexpr const char* sXmlPath = "/recalbox/share/collections/";

    bool ContainsSystem(const SystemData& system) const
    {
      return mSystemLists.empty() ||  mSystemLists.contains(system.Name());
    }

    String Identifier() const { return mIdentifier; }

    String FullName() const { return mFullName; }

    String NameFilter() const { return  mNameFilter; }

    String DescriptionFilter() const { return mDescriptionFilter; }

    String PlatformFilter() const { return mPlatformFilter; }

    String EditorFilter() const { return  mEditorFilter; }

    String RegionFilter() const { return mRegionFilter; }

    FileSorts::Sorts Sort() const { return mSort; }

    GameList Games() const { return mGames; }

    static CollectionList GetCollections();

  private:

    String mIdentifier;
    String mFullName;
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
