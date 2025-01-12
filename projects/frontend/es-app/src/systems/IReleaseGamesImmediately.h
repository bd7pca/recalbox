//
// Created by bkg2k on 12/01/25.
//
#pragma once

// formward declarations
class SystemData;

#include <utils/storage/Array.h>
#include "utils/os/system/Mutex.h"

class IReleaseGamesImmediately
{
  public:
    //! Default constructor
    IReleaseGamesImmediately()
    {
      Mutex::AutoLock locker(sGuardian);
      if (!sRegisteredInterfaces.Contains(this))
        sRegisteredInterfaces.Add(this);
    }
    //! Default destructor
    virtual ~IReleaseGamesImmediately()
    {
      Mutex::AutoLock locker(sGuardian);
      sRegisteredInterfaces.Remove(this);
    }

    /*!
     * @brief Implementation must release immediately all FileData* structures and all derivatives
     */
    virtual void ReleaseAllGamesImmediately() = 0;

    /*!
     * @brief Implementation must release immediately all FileData* structures and all derivatives
     */
    virtual void ReleaseGamesImmediatelyBelongingTo(SystemData* system) = 0;

    /*!
     * @brief Implementation may restart game process from all systems
     */
    virtual void EnfOfExclusiveGameProcess() = 0;

    /*!
     * @brief Implementation may restart game process from the given system
     */
    virtual void EnfOfExclusiveGameProcessBelongingTo(SystemData* system) = 0;

    /*
     * Get registered interfaces
     */

    //! Get all registered interfaces
    static const Array<IReleaseGamesImmediately*>& RegisteredInterfaces() { return sRegisteredInterfaces; }

  private:
    //! Registered listeners
    static Array<IReleaseGamesImmediately*> sRegisteredInterfaces;
    //! Guardian
    static Mutex sGuardian;
};