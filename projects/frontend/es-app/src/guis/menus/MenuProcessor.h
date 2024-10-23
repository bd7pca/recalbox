//
// Created by bkg2k on 17/10/24.
//
#pragma once

#include "systems/SystemData.h"
#include "games/FileData.h"
#include "guis/menus/base/ISubMenuSelected.h"
#include "MenuItemType.h"

//! Forward declaration
class WindowManager;
class SystemManager;
class MenuProvider;

class MenuProcessor : public ISubMenuSelected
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

    //! Called when a submenu is selected
    void SubMenuSelected(int id) final;
};
