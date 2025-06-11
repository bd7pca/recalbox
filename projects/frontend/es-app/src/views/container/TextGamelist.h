//
// Created by bkg2k on 11/06/25.
//
#pragma once

#include "games/FileData.h"
#include "components/TextListComponent.h"
#include "IGamelistContainer.h"
#include "IGamelistEvents.h"
#include "views/PictogramCaches.h"
#include "guis/menus/base/RatingImage.h"

struct TypedFileData
{
  FileData* mData;
  GameType mType;
  // Allow lookuo on FileData, whatever the type is
  bool operator == (const TypedFileData& rhs) const { return mData == rhs.mData; }
  bool operator != (const TypedFileData& rhs) const { return mData != rhs.mData; }
};

class TextGamelist : private TextListComponent<TypedFileData>
                   , public ITextListComponentOverlay<TypedFileData>
                   , public IGamelistContainer
{
  public:
    /*!
     * @brief Constructor
     * @param window Window manager
     * @param system System or nullptr for non system list
     * @param eventReceiver Event receiver
     */
    TextGamelist(WindowManager& window, SystemData* system, IGamelistEvents& eventReceiver, PictogramCaches& pictogramCaches);

    //! Destructor
    ~TextGamelist() override = default;

  protected:
    /*
     * IGamelistContainer Implementation
     */

    /*
     * List management
     */

    /*!
     * @brief Clear the whole list
     * @return This
     */
    IGamelistContainer& ClearGames() final { TextListComponent<TypedFileData>::clear(); return *this; }

    /*!
     * @brief Add a new game
     * @param game Game to add
     * @param displayedName Displayed name
     * @param colorIndex Color index to use to display game name (or whatever)
     * @return This
     */
    IGamelistContainer& AddGames(FileData* game, const String& displayedName, GameType type, int colorIndex) final
    {
      TextListComponent<TypedFileData>::add(displayedName, { .mData=game, .mType=type }, colorIndex);
      return *this;
    }

    /*
     * Appearance management
     */

    /*!
     * @brief Set color at the given index (8 colors max)
     * @param index Color index
     * @param color ARGB Color
     * @return
     */
    IGamelistContainer& SetColor(int index, Colors::ColorARGB color) final { TextListComponent<TypedFileData>::setColorAt(index, color); return *this; }

    /*
     * Game management
     */

    /*!
     * @brief Get game count
     * @return Game count
     */
    int GetGameCount() final { return TextListComponent<TypedFileData>::Count(); }

    /*!
     * @brief Get currently selected game
     * @return Selected game. If the list is empty, the implementation must return a reference to an empty item
     */
    FileData* GetSelectedGame() final { return TextListComponent<TypedFileData>::getSelected().mData; }

    /*!
     * @brief Try to select the given game in the list.
     * @param game Game to select
     * @return True if the game exists on the list and has been selected. False otherwise
     */
    bool SetSelectedGame(FileData* game) final;

    /*!
     * @brief Get selected game index
     * @return Index from 0 to game count - 1
     */
    int GetSelectedGameIndex() final { return TextListComponent<TypedFileData>::getCursorIndex(); }

    /*!
     * @brief Try to set selection to the given index
     * @return True if the index is in the list range and the corresponding game has been selected. False otherwise
     */
    bool SetSelectedGameIndex(int index) final
    {
      if (index < 0 || index > Count() - 1) return false;
      TextListComponent<TypedFileData>::setCursorIndex(index);
      return true;
    }

    /*!
     * @brief Try to lookup index of the given game
     * @return Index of the given game, or -1 if not found
     */
    int LookupGameIndex(const FileData* game) final { return TextListComponent<TypedFileData>::Lookup({ .mData=(FileData*)game, .mType=GameType::Normal}); }

    /*
     * Folder stack management
     */

    /*!
     * @brief Rebuild the whole folder stack from the given game, starting from the top directory down to the game directory.
     * @param from Game from which to rebuild the stack
     * @return This
     */
    IGamelistContainer& RebuildFolderStack(FileData* from) final;

    /*!
     * @brief Get the folder stack depth
     * @return Folder stack depth
     */
    int GetFolderStackDepth() final { return mFolderStack.Count(); }

    /*!
     * @brief Get the current folder list from the top directory down to the current directory
     * @return Directory list (only directories, not fullpath)
     */
    String::List GetBreadcrumb() final;

    /*!
     * @brief Get current folder
     * @return Current folder
     */
    FolderData* GetCurrentFolder() final { return mFolderStack.Peek(); };

  private:
    //! Pictogram cache reference
    PictogramCaches& mPictogramCaches;
    //! Event receiver
    IGamelistEvents& mEventReceiver;
    //! System (virtual/real) - May be null for non-system lists
    SystemData* mSystem;
    //! Folder stack
    Stack<FolderData*> mFolderStack;
    //! Individual decorations (automatically set, depending on whther the system is set or not)
    bool mIndividualDecorations;

    //! Flag width not included any margin
    int mFlagWidth;
    //! Flag margin
    int mFlagMargin;

    //! Right decoration color (top-left)
    Colors::ColorARGB mDecorationColorTopLeft;
    //! Right decoration color (top-right)
    Colors::ColorARGB mDecorationColorTopRight;
    //! Right decoration color (bottom-left)
    Colors::ColorARGB mDecorationColorBottomLeft;
    //! Right decoration color (bottom-right)
    Colors::ColorARGB mDecorationColorBottomRight;

    //! Decoration cache per system
    HashMap<SystemData*, RecalboxConf::GamelistDecoration> mSystemDecorations;
    //! Decoration of the current system (if available)
    RecalboxConf::GamelistDecoration mSystemDecoration;

    //! Rating
    RatingImage mHeaderStars;

    /*!
     * @brief Get decoration from system or from game is systel is not set, and cache it for faster access
     * @param game Game to fetch system from, if required
     * @return Decoration
     */
    RecalboxConf::GamelistDecoration Decoration(FileData* game)
    {
      if (mSystem != nullptr) return mSystemDecoration;
      RecalboxConf::GamelistDecoration* decoration = mSystemDecorations.try_get(&game->System());
      if (decoration != nullptr) return *decoration;
      RecalboxConf::GamelistDecoration newDecoration = RecalboxConf::Instance().GetSystemGamelistDecoration(game->System());
      mSystemDecorations[&game->System()] = newDecoration;
      return newDecoration;
    }

    //! Get a color or half the color
    static Colors::ColorARGB HalfColor(Colors::ColorARGB c, bool half) { return half ? ((c & 0xFFFFFF00) | ((c >> 1) & 0x7F)) : c; }

    /*
     * ITextListComponentOverlay<FileData*> implementation
     */

    /*!
     * @brief Apply (draw) an overlay in the given item rectangle and adjust rectangle position/size
     * so that the text won't draw over the overlay if required
     * @param parentTrans Parent transform matrice
     * @param position Top/Left of the item rectangle
     * @param size  Width/Height of the item rectangle
     * @param data Linked data
     */
    void OverlayApply(const Transform4x4f& parentTrans, const Vector2f& position, const Vector2f& size, int labelWidth, TypedFileData const& data, unsigned int& color) final;

    /*!
     * @brief Get the left offset (margin to the text) if any
     * @return left offset
     */
    float OverlayGetLeftOffset(TypedFileData const& data, int labelWidth) final;

    /*!
     * @brief Get the right offset (margin from text to right limit) if any
     * @return right offset
     */
    float OverlayGetRightOffset(TypedFileData const& data, int labelWidth) final;

    /*
     * Component override
     */

    /*!
     * @brief Called once per frame
     * @param deltatime Milisecond elasped since the last frame (caped to 1000ms)
     */
    void Update(int deltatime) final;

    /*!
     * @brief Called once par frame to render the list
     * @param parentTrans Translation to apply
     */
    void Render(const Transform4x4f& parentTrans) final;

    /*!
     * @brief Process extended actions
     * @param event Event to process
     * @return true if the event has been processed, false otherwise
     */
    bool ProcessInput(const InputCompactEvent& event) final;

};
