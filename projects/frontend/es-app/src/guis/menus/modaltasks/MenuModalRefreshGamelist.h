//
// Created by bkg2k on 11/03/25.
//
#pragma once

#include <utils/storage/Array.h>
#include "IMenuModelTask.h"
#include "systems/ISystemScan.h"

class SystemData;
class WindowManager;
class SystemManager;
typedef Array<SystemData*> SystemArray;

class MenuModalRefreshGamelist : private IMenuModalTask<SystemArray, bool>
                               , private ISystemScan
{
  public:
    static void CreateDeviceInitializer(WindowManager& window, SystemManager& systemManager, const SystemArray& systems)
    {
      // Create new instance
      IMenuModalTask* task = new MenuModalRefreshGamelist(window, systemManager, systems);
      window.pushGui(task);
      task->StartTask();
    }

    //! Scrape new games
    static void RunScraper(WindowManager& window, SystemManager& systemManager, FileData::List games);

  private:
    //! System manager reference
    SystemManager& mSystemManager;
    //! System list to refresh
    SystemArray mSystems;
    //! List of added games for optional scraping
    FileData::List mAddedGames;
    //! Total Added
    int mTotalAdded;
    //! Total Removed
    int mTotalRemoved;
    //! Currently added
    int mCurrentAdded;
    //! Currently removed Removed
    int mCurrentRemoved;

    //! Constructor
    explicit MenuModalRefreshGamelist(WindowManager& window, SystemManager& systemManager, const SystemArray & systems);

    /*
     * Task/Long operations
     */

    /*!
     * @brief Execture network operation
     * @param parameter Network operation required to execute
     * @return True if the operation was successful
     */
    bool TaskExecute(const SystemArray& parameter) final;

    /*!
     * @brief Receive the status of network operations
     * @param parameter original input parameter
     * @param result Result state
     */
    void TaskComplete(const bool& result) final;

    /*
     * ISystemScan interface implementation
     */

    /*!
     * @brief Initiate the system scan
     * @param system System being scanned
     */
    void SystemScanStart(const SystemData& system) final;

    /*!
     * @brief Called once per file being scanned during all the scan process
     * @param system System being scanned
     * @param added Games added so far
     * @param removed Games removed so far
     */
    void SystemScanProgress(const SystemData& system, const Path& path) final;

    /*!
     * @brief Called once per added file
     * @param system Target system
     * @param path Fullpath of added game
     * @param game Added game structure
     */
    void SystemScanGameAdded(const SystemData& system, Path& path, FileData& game) final;

    /*!
     * @brief Called once per removed file
     * @param system Target system
     * @param game Removed game structure
     */
    void SystemScanGameRemoved(const SystemData& system, FileData& game) final;

    /*!
     * @brief Called at the end of scanning process
     * @param added Total added games
     * @param removed Total removed games
     */
    void SystemScanEnd(SystemData& system) final;
};
