//
// Created by bkg2k on 17/10/24.
//
#pragma once

#include "systems/SystemData.h"
#include "games/FileData.h"
#include "MenuItemType.h"
#include "guis/menus/base/ISubMenuSelected.h"
#include "guis/menus/base/ISelectorChanged.h"
#include "guis/menus/base/IActionTriggered.h"
#include "guis/menus/base/ISwitchChanged.h"
#include "hardware/devices/storage/StorageDevices.h"
#include "guis/menus/base/SelectorEntry.h"
#include "Upgrade.h"
#include "ResolutionAdapter.h"
#include "scraping/scrapers/ScrapingMethod.h"
#include "guis/menus/base/IEditableChanged.h"

//! Forward declaration
class WindowManager;
class SystemManager;
class MenuProvider;

class MenuProcessor : public ISubMenuSelected
                    , public ISingleSelectorChanged<String>
                    , public ISingleSelectorChanged<StorageDevices::Device>
                    , public ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperImageType>
                    , public ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperVideoType>
                    , public ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperRegionPriority>
                    , public ISingleSelectorChanged<Languages>
                    , public ISingleSelectorChanged<Regions::GameRegions>
                    , public ISingleSelectorChanged<ScraperNameOptions>
                    , public ISingleSelectorChanged<ScraperType>
                    , public ISingleSelectorChanged<ScrapingMethod>
                    , public IMultiSelectorChanged<SystemData*>
                    , public IActionTriggered
                    , public ISwitchChanged
                    , public IEditableChanged
{
  public:
    /*!
     * @brief Constructor
     * @param window Window manager
     * @param systemManager System manager
     * @param provider Menu provider
     */
    MenuProcessor(WindowManager& window, SystemManager& systemManager, MenuProvider& provider)
      : mWindow(window)
      , mSystemManager(systemManager)
      , mMenuProvider(provider)
      , mSystem(nullptr)
      , mGame(nullptr)
    {
    }

    //! Reset current ghame & system
    void ResetCurrentGame()
    {
      mSystem = nullptr;
      mGame = nullptr;
    }

    /*!
     * @brief Set current game & displayed system for game/system related menus
     * @param system Displayed system (may be different the system the game belongs to)
     * @param game Selected/Displayed game
     */
    void SetCurrentGame(SystemData& system, FileData& game)
    {
      mSystem = &system;
      mGame = &game;
    }

    /*!
     * @brief Check of a menu is selectable or must be grayed. All submenu are selectable by defayt
     * @param identifier Submenu identifier
     * @return True to make the menu selectable, false otherwose
     */
    bool IsMenuUnselectable(const String& identifier);

    //! Get current system
    [[nodiscard]] ::SystemManager& SystemManager() const { return mSystemManager; }

    //! Get current system
    [[nodiscard]] SystemData* System() const { return mSystem; }

    //! Get curren tgame
    [[nodiscard]] FileData* Game() const { return mGame; }

    //! Get storage devices
    [[nodiscard]] const ::StorageDevices& StorageDevices() const { return mStorageDevices; }

    //! Get version string
    static String GetVersionString() { return Upgrade::CurrentVersion().Append(" (").Append(Board::Instance().GetBoardName()).Append(' ').Append(Board::Instance().GetDataBusSize()).Append("bits").Append(')'); }
    //! Get Storage List
    SelectorEntry<StorageDevices::Device>::List GetStorageEntries(int& currentIndex);
    //! Get Culture List
    static SelectorEntry<String>::List GetCultureEntries();
    //! Get Keyboard List
    static SelectorEntry<String>::List GetKeyboardEntries();
    //! Get TimeZone List
    static SelectorEntry<String>::List GetTimeZones();
    //! Get resolution list for Kodi
    SelectorEntry<String>::List GetKodiResolutionsEntries();
    //! Get available scraping methods
    static SelectorEntry<ScrapingMethod>::List GetScrapingMethods();
    //! Get scrapable system list
    SelectorEntry<SystemData*>::List GetScrapableSystemsEntries();
    //! Get available scrappers
    static SelectorEntry<ScraperType>::List GetScrapersEntries();
    //! Get name retrieval methods when scraping
    static SelectorEntry<ScraperNameOptions>::List GetScraperNameOptionsEntries();
    //! Get available scraped image types
    static SelectorEntry<ScreenScraperEnums::ScreenScraperImageType>::List GetScraperImagesEntries();
    //! Get available scraped thumbnail types
    static SelectorEntry<ScreenScraperEnums::ScreenScraperImageType>::List GetScraperThumbnailsEntries();
    //! Get available scraped video types
    static SelectorEntry<ScreenScraperEnums::ScreenScraperVideoType>::List GetScraperVideosEntries();
    //! Get scraped region priority
    static SelectorEntry<ScreenScraperEnums::ScreenScraperRegionPriority>::List GetScraperRegionOptionsEntries();
    //! Get favorite region when scrping
    static SelectorEntry<Regions::GameRegions>::List GetScraperRegionsEntries();
    //! Get available scraped languages
    static SelectorEntry<Languages>::List GetScraperLanguagesEntries();
    //! Get scraper login
    String GetScraperLogin(ScraperType type);
    //! Get scraper password
    String GetScraperPassword(ScraperType type);
    //! Set scraper login
    void SetScraperLogin(ScraperType type, const String& login);
    //! Set scraper password
    void SetScraperPassword(ScraperType type, const String& password);
    //! Credential required for the current scraper?
    bool HasScraperCredentials(ScraperType type);

  private:
    /*
     * Global references
     */

    //! Window reference
    WindowManager& mWindow;
    //! SystemManager reference
    ::SystemManager& mSystemManager;
    //! Menu provider reference
    MenuProvider& mMenuProvider;

    /*
     * Game/System references - may be null
     */

    //! System in use (displayed system)
    SystemData* mSystem;
    //! Game in use (current selected game)
    FileData* mGame;

    /*
     * Object required by menus
     */

    //! Storage devices
    ::StorageDevices mStorageDevices;
    //! Resolution Adapter
    ResolutionAdapter mResolutionAdapter;

    /*
     * Sub menus
     */

    void SubMenuSelected(int id) final;

    /*
     * IActionTriggered implementation
     */

    void MenuActionTriggered(ItemAction& item, int id) final;

    /*
     *  ISwitchChanged implementation
     */

    void MenuSwitchChanged(int id, bool& value) final;

    /*
     * IOptionListComponent<String> implementation
     */

    void MenuSingleChanged(int id, int index, const String& value) final;

    /*
     * IOptionListComponent<StorageDevices::Device> implementation
     */

    void MenuSingleChanged(int id, int index, const StorageDevices::Device& value) final;

    /*
     * ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperImageType> implementations
     */

    void MenuSingleChanged(int id, int index, const ScreenScraperEnums::ScreenScraperImageType& value) final;

    /*
     * ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperVideoType> implementations
     */

    void MenuSingleChanged(int id, int index, const ScreenScraperEnums::ScreenScraperVideoType& value) final;

    /*
     * ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperRegionPriority> implementations
     */

    void MenuSingleChanged(int id, int index, const ScreenScraperEnums::ScreenScraperRegionPriority& value) final;

    /*
     * ISingleSelectorChanged<Regions::GameRegions> implementations
     */

    void MenuSingleChanged(int id, int index, const Regions::GameRegions& value) final;

    /*
     * ISingleSelectorChanged<Languages> implementations
     */

    void MenuSingleChanged(int id, int index, const Languages& value) final;

    /*
     * ISingleSelectorChanged<ScraperNameOptions> implementation
     */

    void MenuSingleChanged(int id, int index, const ScraperNameOptions& value) final;

    /*
     * ISingleSelectorChanged<ScraperFactory::ScraperType> implementation
     */

    void MenuSingleChanged(int id, int index, const ScraperType& value) final;

    /*
     * ISingleSelectorChanged<ScraperFactory::ScraperType> implementation
     */

    void MenuSingleChanged(int id, int index, const ScrapingMethod& value) final;

    /*
     * IMultiSelectorChanged<SystemData*> implementation
     */

    void MenuMultiChanged(int id, int index, const std::vector<SystemData*>& value) final;

    /*
     * IEditableChanged
     */

    void MenuEditableChanged(ItemEditable& item, int id, const String& newText) final;
};
