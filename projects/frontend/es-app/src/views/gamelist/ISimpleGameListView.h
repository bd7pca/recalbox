#pragma once

#include <guis/Gui.h>
#include <components/ImageComponent.h>
#include <components/TextComponent.h>
#include "themes/ThemeExtras.h"
#include "IArcadeGamelistInterface.h"
#include "SlowDataInformation.h"
#include "views/PictogramCaches.h"
#include "GamelistViewType.h"
#include "guis/ItemTracker/QuickJumpItemHolder.h"
#include "guis/ItemTracker/IQuickJumpTracker.h"
#include <systems/SystemData.h>

class SystemManager;

enum class FileChangeType
{
  Added,
  Run,
  MetadataChanged,
  Removed,
  Sorted,
  DisplayUpdated,
};

class ISimpleGameListView : public Gui
                          , private IThemeSwitchable
                          , private IQuickJumpTracker
{
  public:
    enum class Change
    {
      Resort, //!< New sorting required
      Update, //!< Update lists
    };

    ISimpleGameListView(WindowManager& window, SystemManager& systemManager, SystemData& system, const IGlobalVariableResolver& resolver, PictogramCaches& flagCache);

    ~ISimpleGameListView() override = default;

    void ShowQuickJump();

    /*!
     * @brief Get Arcade interface
     * @return Arcade interface or nullptr
     */
    virtual IArcadeGamelistInterface* getArcadeInterface() { return nullptr; }

    /*!
     * @brief Called when a major change occurs on the system
     * @param change Change type
     */
    virtual void onChanged(Change change);

    /*!
     * @brief Refresh name & properties of the given item
     */
    virtual void RefreshItem(FileData* game) = 0;

    bool ProcessInput(const InputCompactEvent& event) override;

    bool CollectHelpItems(Help& help) override;

    void onHide() override { StopListScrolling(); }

    //! Implementation must stop any move
    virtual void StopListScrolling() = 0;

    /*!
     * @brief Move to next or previous letter in the gamelist
     * @param forward True to move forward, false to move back
     */
    virtual void JumpToNextLetter(bool forward);

    [[nodiscard]] SystemData& System() const { return mSystem; }

    void updateInfoPanel();

    [[nodiscard]] virtual int Count() const = 0;

    [[nodiscard]] virtual bool IsEmpty() const = 0;

    virtual FileData* getCursor() = 0;

    virtual FileData* getDataAt(int i) = 0;

    virtual const String& getCursorText() = 0;

    virtual const String& getCursorTextAt(int i) = 0;

    virtual void setCursorStack(FileData*) = 0;

    virtual void setCursor(FileData*) = 0;

    virtual int getCursorIndex() = 0;

    virtual int getCursorIndexMax() = 0;

    virtual void setCursorIndex(int) = 0;

    virtual void OnGameSelected() = 0;

    virtual void removeEntry(FileData* fileData) = 0;

    /*!
     * @brief Return view name as seen in themes
     * @return View name
     */
    [[nodiscard]] virtual const char* getName() const = 0;

    /*!
     * @brief Identofy every gamelist view with an unique type
     * @return Type
     */
    [[nodiscard]] virtual GamelistViewType Type() const = 0;

    virtual void DoUpdateGameInformation(bool update) = 0;

    virtual void populateList(const FolderData& folder) = 0;

    virtual void refreshList() = 0;

    /*!
     * @brief Called back from view manager when a game exited and the user is back to the gamelist
     * @param game Game ran
     */
    virtual void ReturnedFromGame(FileData* game) { (void)game; }

    /*!
     * @brief Implementation may return a filelist than may be used to quick move or jump.
     * ArcadeView for exemple may choose to return parent-only items.
     * @return List of FileData
     */
    virtual FileData::List GetHighLevelFileList() = 0;

    /*!
     * @brief Must be called right after the constructor
     */
    void DoInitialize()
    {
      Initialize();
      SwitchToTheme(mSystem.Theme(), false, nullptr);
      populateList(mSystem.MasterRoot());
    }

    /*!
     * @brief Get available regions from the current game list
     * @return Region list (may be empty)
     */
    virtual Regions::List AvailableRegionsInGames() = 0;

    /*!
     * @brief Check if the current game (under cursor) has p2k file available
     * @return True if at least one p2k file has been found
     */
    [[nodiscard]] virtual bool HasCurrentGameP2K() const = 0;

    /*!
     * @brief Gamelist may update thos information if required
     * @param info
     */
    virtual void UpdateSlowData(const SlowDataInformation& info) = 0;

    /*!
     * @brief Refrest a list refresh
     */
    void ListRefreshRequired() { mListRefreshRequired = true; }

    //! Refresh list
    void Update(int deltatime) override
    {
      Gui::Update(deltatime);
      (void)deltatime;
      if (mListRefreshRequired)
        refreshList();
    }

    /*!
     * @brief Remove the current game if it's currently shown, then refresh the list
     * @param game Game to remove
     */
    virtual void RemoveGame(FileData& game) = 0;

  protected:
    /*!
     * @brief Called right after the constructor
     */
    virtual void Initialize() = 0;

    virtual void launch(FileData* game) = 0;

    virtual void clean() = 0;

    virtual FileData* getEmptyListItem() = 0;

    /*!
     * @brief Get raw text display name w/o any icon or decoration
     * @param game Game from wich to get the name
     * @return Raw display name
     */
    virtual String GetRawDisplayName(const FileData& game) = 0;

    // Configuration cache
    RecalboxConf& mConf;

    //! Flag texture cache
    PictogramCaches& mPictogramCaches;

    //! Global variabel resolver
    const IGlobalVariableResolver& mResolver;

    SystemData& mSystem;

    //! SystemManager instance
    SystemManager& mSystemManager;

    TextComponent mHeaderText;
    ImageComponent mHeaderImage;
    ImageComponent mBackground;

    ThemeExtras mThemeExtras;

    std::stack<FolderData*> mCursorStack;

    //! Item tracker
    QuickJumpItemHolder mTrackedItems;

    /*
     * IThemeSwitchable
     */

    /*!
     * @brief Gamelist view process their own attached system
     * @return SystemData
     */
    [[nodiscard]] SystemData* SystemTheme() const override { return &mSystem; };

    /*!
     * @brief Called when theme switch.
     * @param theme New Theme
     * @param refreshOnly True if we need to refresh the current view only
     */
    void SwitchToTheme(const ThemeData& theme, bool refreshOnly, IThemeSwitchTick* interface) override;

    /*!
     * @brief Ack a list refresh
     */
    void ListRefreshed() { mListRefreshRequired = false; }

    //! Is this the favorite gamelist?
    bool IsFavoriteSystem() { return mSystem.IsFavorite(); }

  private:
    //! Is list moving vertically?
    bool mVerticalMove;
    //! List need list refresh ?
    bool mListRefreshRequired;

    //! Is this the favorite gamelist?
    bool IsFavoriteSystem() { return mSystem.IsFavorite(); }


    /*
     * IQuickJump§Tracker implementation
     */

    /*!
     * @brief Called when the user select a new item to move to
     * @param item Item to move to
     */
    void QuickJumpTo(FileData* item) override;
};
