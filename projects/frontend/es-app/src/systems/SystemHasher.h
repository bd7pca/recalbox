//
// Created by bkg2k on 02/03/23.
//
#pragma once

#include <utils/os/system/Thread.h>
#include <utils/os/system/Signal.h>
#include <utils/storage/Queue.h>
#include <systems/SystemData.h>
#include "IReleaseGamesImmediately.h"

// Forward declaration
class SystemManager;

class SystemHasher : private Thread
                   , private IReleaseGamesImmediately
{
  public:
    //! Constructor
    explicit SystemHasher(SystemManager& systemManager);

    //! Destructor
    ~SystemHasher() override;

    //! Push a new system to auto-hash
    void Push(SystemData* system);

    //! Application is about to quit - stop any processing asap
    void MustQuit();

    //! Must abord current hash?
    [[nodiscard]] bool IsAborting() const { return mAbort; }

  private:
    //! System manager reference
    SystemManager& mSystemManager;
    //! Working signal
    Signal mSignal;
    //! Queue protector
    Mutex mLocker;
    //! Hash locker
    Mutex mHashLocker;
    //! System queue
    ::Queue<SystemData*> mQueue;
    //! Abort current hash calculation immediately
    bool mAbort;

    /*!
     * @brief Check missing hashed and calculate them all
     * @param system System to check for missing hashes
     */
    void CheckMissingHashes(SystemData& system);

    /*
     * Thread implementation
     */

    /*!
     * @brief Break the thread asap
     */
    void Break() override { mSignal.Fire(); }

    /*!
     * @brief Process missing hashes in the queued systems
     */
    void Run() override;

    /*
     * IReleaseGamesImmediately implementation
     */

    /*!
     * @brief Implementation must release immediately all FileData* structures and all derivatives
     */
    void ReleaseAllGamesImmediately() final;

    /*!
     * @brief Implementation must release immediately all FileData* structures and all derivatives
     */
    void ReleaseGamesImmediatelyBelongingTo(SystemData* system) final { (void)system; ReleaseAllGamesImmediately(); }

    /*!
     * @brief Implementation may restart game process from all systems
     */
    void EnfOfExclusiveGameProcess() final;

    /*!
     * @brief Implementation may restart game process from the given system
     */
    void EnfOfExclusiveGameProcessBelongingTo(SystemData* system) final { (void)system; EnfOfExclusiveGameProcess(); };
};
