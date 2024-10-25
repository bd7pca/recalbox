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
#include "hardware/devices/storage/StorageDevices.h"
#include "guis/menus/base/SelectorEntry.h"
#include "Upgrade.h"

//! Forward declaration
class WindowManager;
class SystemManager;
class MenuProvider;

class MenuProcessor : public ISubMenuSelected
                    , public ISingleSelectorChanged<String>
                    , public ISingleSelectorChanged<StorageDevices::Device>
                    , public IActionTriggered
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
    ::SystemManager& SystemManager() const { return mSystemManager; }

    //! Get current system
    SystemData* System() const { return mSystem; }

    //! Get curren tgame
    FileData* Game() const { return mGame; }

    //! Get storage devices
    const StorageDevices& StorageDevbices() const { return mStorageDevices; }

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

  private:
    //! Window reference
    WindowManager& mWindow;
    //! SystemManager reference
    ::SystemManager& mSystemManager;
    //! Menu provider reference
    MenuProvider& mMenuProvider;

    //! System in use (displayed system)
    SystemData* mSystem;
    //! Game in use (current selected game)
    FileData* mGame;

    //! Storage devices
    StorageDevices mStorageDevices;

    /*
     * Sub menus
     */

    void SubMenuSelected(int id) final;

    /*
     * Action
     */

    void MenuActionTriggered(int id) final;

    /*
     * IOptionListComponent<String> implementation
     */

    void MenuSingleChanged(int id, int index, const String& value) final;

    /*
     * IOptionListComponent<StorageDevices::Device> implementation
     */

    void MenuSingleChanged(int id, int index, const StorageDevices::Device& value) final;
};
