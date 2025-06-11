//
// Created by bkg2k on 11/06/25.
//
#pragma once

#include "utils/gl/Colors.h"
#include "GameType.h"
#include "views/container/HeaderData.h"

class IGamelistContainer
{
  public:
    //! Default destructor
    virtual ~IGamelistContainer() = default;

    /*
     * List management
     */

    /*!
     * @brief Clear the whole list
     * @return This
     */
    virtual IGamelistContainer& ClearGames() = 0;

    /*!
     * @brief Add a new game
     * @param game Game to add
     * @param displayedName Displayed name
     * @param type Game type
     * @param colorIndex Color index to use to display game name (or whatever)
     * @return This
     */
    virtual IGamelistContainer& AddGames(FileData* game, const String& displayedName, GameType type, int colorIndex) = 0;

    /*!
     * @brief Add a new game using color index 0
     * @param game Game to add
     * @param displayedName Displayed name
     * @param type Game type
     * @return This
     */
    IGamelistContainer& AddGames(FileData* game, const String& displayedName, GameType type)
    {
      return AddGames(game, displayedName, type, 0);
    }

    /*!
     * @brief Add a new game using color index 0 & normal game type
     * @param game Game to add
     * @param displayedName Displayed name
     * @return This
     */
    IGamelistContainer& AddGames(FileData* game, const String& displayedName)
    {
      return AddGames(game, displayedName, GameType::Normal, 0);
    }

    /*!
     * @brief Add a folder
     * @param folder Folder to add
     * @param colorIndex Color index
     * @return
     */
    virtual IGamelistContainer& AddFolder(FolderData* folder, int colorIndex) = 0;

    /*!
     * @brief Add a Header
     * @param folder Folder to add
     * @param colorIndex Color index
     * @return
     */
    virtual IGamelistContainer& AddHeader(HeaderData* header, int colorIndex) = 0;

    /*
     * Appearance management
     */

    /*!
     * @brief Set color at the given index (8 colors max)
     * @param index Color index
     * @param color ARGB Color
     * @return
     */
    virtual IGamelistContainer& SetColor(int index, Colors::ColorARGB color) = 0;

    /*
     * Game management
     */

    /*!
     * @brief Get game count
     * @return Game count
     */
    virtual int GetGameCount() = 0;

    /*!
     * @brief Get currently selected game
     * @return Selected game. If the list is empty, the implementation must return a reference to an empty item
     */
    virtual FileData* GetSelectedGame() = 0;

    /*!
     * @brief Try to select the given game in the list.
     * @param game Game to select
     * @return True if the game exists on the list and has been selected. False otherwise
     */
    virtual bool SetSelectedGame(FileData* game) = 0;

    /*!
     * @brief Get selected game index
     * @return Index from 0 to game count - 1
     */
    virtual int GetSelectedGameIndex() = 0;

    /*!
     * @brief Try to set selection to the given index
     * @param index index to set
     * @return True if the index is in the list range and the corresponding game has been selected. False otherwise
     */
    virtual bool SetSelectedGameIndex(int index) = 0;

    /*!
     * @brief Try to lookup index of the given game
     * @return Index of the given game, or -1 if not found
     */
    virtual int LookupGameIndex(const FileData* game) = 0;

    /*
     * Folder stack management
     */

    /*!
     * @brief Rebuild the whole folder stack from the given game, starting from the top directory down to the game directory.
     * @param from Game from which to rebuild the stack
     * @return This
     */
    virtual IGamelistContainer& RebuildFolderStack(FileData* from) = 0;

    /*!
     * @brief Get the folder stack depth
     * @return Folder stack depth
     */
    virtual int GetFolderStackDepth() = 0;

    /*!
     * @brief Get the current folder list from the top directory down to the current directory
     * @return Directory list (only directories, not fullpath)
     */
    virtual String::List GetBreadcrumb() = 0;

    /*!
     * @brief Get current folder
     * @return Current folder
     */
    virtual FolderData* GetCurrentFolder() = 0;
};