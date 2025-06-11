//
// Created by bkg2k on 11/06/25.
//
#pragma once

// Forward declaration
class FileData;

class IGamelistEvents
{
  public:
    //! Default destructor
    virtual ~IGamelistEvents() = default;

    /*!
     * @brief Called when the list moved onto a new game
     * @param game Selected game
     * @param index Game index in the list
     */
    virtual void OnGameSelected(FileData* game, int index) = 0;

    /*!
     * @brief Called when a game has been validated ("Valid" button pressed, then released)
     * @param game Selected game
     * @param index Game index in the list
     */
    virtual void OnGameValidated(FileData* game, int index) = 0;
};