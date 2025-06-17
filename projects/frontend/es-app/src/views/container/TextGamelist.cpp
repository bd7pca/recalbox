//
// Created by bkg2k on 11/06/25.
//

#include "TextGamelist.h"
#include <games/FolderData.h>
#include <systems/SystemData.h>

TextGamelist::TextGamelist(WindowManager& window, SystemData* system, IGamelistEvents& eventReceiver, PictogramCaches& pictogramCaches)
  : TextListComponent<TypedFileData>(window)
  , mPictogramCaches(pictogramCaches)
  , mEventReceiver(eventReceiver)
  , mSystem(system)
  , mIndividualDecorations(system == nullptr)
  , mFlagWidth(0)
  , mFlagMargin(Renderer::Instance().Is480pOrLower() ? 1 : 2)
  , mDecorationColorTopLeft(0xFFFFFFFF)
  , mDecorationColorTopRight(0xFFFFFFFF)
  , mDecorationColorBottomLeft(0xFFFFFFFF)
  , mDecorationColorBottomRight(0xFFFFFFFF)
  , mSystemDecoration(system != nullptr ? RecalboxConf::Instance().GetSystemGamelistDecoration(*system) : RecalboxConf::GamelistDecoration::None)
  , mHeaderStars(Math::roundi(getFont()->Height()))
{
  SetCursorChangedCallback(this);
  SetOverlayInterface(this);
}

bool TextGamelist::SetSelectedGame(FileData* game)
{
  if (!setCursor({ .mData=game, .mType=GameType::Normal }))
  {
    RebuildFolderStack(game);
    return setCursor({ .mData=game, .mType=GameType::Normal });
  }
  return true;
}

IGamelistContainer& TextGamelist::RebuildFolderStack(FileData* from)
{
  FolderData* folder = from->Parent();
  mFolderStack.Clear();
  while((folder != nullptr) && !folder->IsTopMostRoot())
  {
    mFolderStack.Push(folder);
    folder = folder->Parent();
  }
  mFolderStack.Reverse();
  return *this;
}

String::List TextGamelist::GetBreadcrumb()
{
  String::List result;
  for(FolderData* folder : mFolderStack)
    result.push_back(folder->Metadata().RomFileOnly().Filename());
  return result;
}

IGamelistContainer& TextGamelist::EnterFolder(FolderData* folder)
{
  if (LookupGameIndex(folder) < 0) RebuildFolderStack(folder);
  mFolderStack.Push(folder);
  return *this;
}

FolderData* TextGamelist::ExitFolder()
{
  if (!mFolderStack.Empty()) mFolderStack.PopAndDelete();
  return !mFolderStack.Empty() ? mFolderStack.Peek() : &mSystem->MasterRoot();
}

FileData::List TextGamelist::GetHeaderGames(HeaderData* header)
{
  FileData::List result;
  bool found = false;
  for(auto& entry : TextListComponent::mEntries)
  {
    if (found && entry.object.mData->IsGame())
      result.Add(entry.object.mData);
    if (entry.object.mData->IsHeader())
    {
      if (found) break; // found another header, just break;
      if (entry.object.mData == header) found = true; // found the requested header
    }
  }
  return FileData::List();
}

bool TextGamelist::MoveToNextHeader()
{
  for(int i = TextListComponent::getCursorIndex() + 1; i < TextListComponent::size(); ++i)
    if (TextListComponent::getObjectAt(i).mData->IsHeader())
    {
      TextListComponent::setCursorIndex(i);
      return getCursorIndex() == i;
    }
  return false;
}

bool TextGamelist::MoveToPreviousHeader()
{
  for(int i = TextListComponent::getCursorIndex(); --i >= 0;)
    if (TextListComponent::getObjectAt(i).mData->IsHeader())
    {
      TextListComponent::setCursorIndex(i);
      return getCursorIndex() == i;
    }
  return false;
}

bool TextGamelist::RemoveGame(FileData* game)
{
  TextListComponent::remove({ .mData=game, .mType=GameType::Normal });
  return false;
}

IGamelistContainer& TextGamelist::MoveRelative(int step)
{
  int position = GetSelectedGameIndex();
  // Add step & clamp into list range
  int newPosition = Math::clampi(position + step, 0, (int)mEntries.size());
  // If the position was already on boundaries, wrap
  if (position == newPosition) newPosition = newPosition == 0 ? (int)mEntries.size() - 1 : 0;
  // Set
  SetSelectedGameIndex(newPosition);
  return *this;
}


/* ===================================================
 *  Component
 * =================================================== */

void TextGamelist::Update(int deltatime)
{
  TextListComponent::Update(deltatime);
}

void TextGamelist::Render(const Transform4x4f& parentTrans)
{
  // Calculate some constant per frame
  mFlagWidth = (int)(getFont()->Height() * (71.f / 48.f));

  // Render
  TextListComponent::Render(parentTrans);
}

bool TextGamelist::ProcessListInput(const InputCompactEvent& event)
{
  if (event.ValidReleased())
  {
    FileData* game = GetSelectedGame();
    int index = GetSelectedGameIndex();

    // ============ SELECTION

    if (game->IsGame()) mEventReceiver.OnGameValidated(*this, game, index);
    else if (game->IsFolder()) mEventReceiver.OnFolderValidated(*this, (FolderData*)game, index);
    else if (game->IsHeader())
    {
      HeaderData* header = (HeaderData*)game;
      if (header->IsFolded()) mEventReceiver.OnUnfoldHeader(*this, header, index);
      else mEventReceiver.OnFoldHeader(*this, header, index);
    }

    // ============ MOVES

    if (event.L2Pressed() || (!RecalboxConf::Instance().GetQuickSystemSelect() && event.AnyPrimaryLeftReleased())) MoveRelative(-10);
    if (event.R2Pressed() || (!RecalboxConf::Instance().GetQuickSystemSelect() && event.AnyPrimaryRightReleased())) MoveRelative(10);

    return true;
  }

  return TextListComponent::ProcessInput(event);
}

/* ===================================================
 *  Left Decorations
 * =================================================== */

/* ===================================================
 *  Right Decorations
 * =================================================== */

RecalboxConf::GamelistDecoration TextGamelist::Decoration(FileData* game)
{
  if (mSystem != nullptr) return mSystemDecoration;
  RecalboxConf::GamelistDecoration* decoration = mSystemDecorations.try_get(&game->System());
  if (decoration != nullptr) return *decoration;
  RecalboxConf::GamelistDecoration newDecoration = RecalboxConf::Instance().GetSystemGamelistDecoration(game->System());
  mSystemDecorations[&game->System()] = newDecoration;
  return newDecoration;
}

/* ===================================================
 *  List overlays
 * =================================================== */

void TextGamelist::OverlayApply(const Transform4x4f& parentTrans, const Vector2f& position, const Vector2f& size, int labelWidth, TypedFileData const& data, unsigned int& color)
{
  (void)labelWidth;
  (void)parentTrans;
  (void)color;

  int flagHeight = Math::roundi(getFont()->Height());

  // Right part
  int w = Math::roundi(OverlayGetRightOffset(data, labelWidth));
  if (w != 0 && data.mData->IsGame())
  {
    int y = (int) (position.y() + ((size.y() - (float) flagHeight) / 2.f));
    int x = (int)(position.x() + size.x());

    // Color shift
    bool fade = data.mData != getSelected().mData;

    /*
     * ----------- Fixed length decorations
     */

    RecalboxConf::GamelistDecoration decorations = Decoration(data.mData);

    // Genre
    if (hasFlag(decorations, RecalboxConf::GamelistDecoration::Genre))
      if (data.mData->Metadata().GenreId() != GameGenres::None)
      {
        std::shared_ptr<TextureResource>& genreTexture = mPictogramCaches.GetGenre(data.mData->Metadata().GenreId(), flagHeight);
        // Draw
        x -= mFlagWidth;
        Renderer::DrawTexture(*genreTexture, x, y, mFlagWidth, flagHeight, true,
                              HalfColor(mDecorationColorTopLeft, fade),
                              HalfColor(mDecorationColorTopRight, fade),
                              HalfColor(mDecorationColorBottomRight, fade),
                              HalfColor(mDecorationColorBottomLeft, fade));
        x -= mFlagMargin;
      }

    // Players
    if (hasFlag(decorations, RecalboxConf::GamelistDecoration::Players))
    {
      std::shared_ptr<TextureResource>& playerTexture = mPictogramCaches.GetPlayers(data.mData->Metadata().PlayerMin(), data.mData->Metadata().PlayerMax(), flagHeight);
      // Draw
      x -= mFlagWidth;
      Renderer::DrawTexture(*playerTexture, x, y, mFlagWidth, flagHeight, true,
                            HalfColor(mDecorationColorTopLeft, fade),
                            HalfColor(mDecorationColorTopRight, fade),
                            HalfColor(mDecorationColorBottomRight, fade),
                            HalfColor(mDecorationColorBottomLeft, fade));
      x -= mFlagMargin;
    }

    // Support type
    if (hasFlag(decorations, RecalboxConf::GamelistDecoration::SupportType))
      if (data.mData->Metadata().SupportType() != SupportTypes::Unknown)
      {
        // Draw side
        std::shared_ptr<TextureResource>& typeTexture = mPictogramCaches.GetSupportType(data.mData->Metadata().SupportType(), flagHeight);
        x -= (int)typeTexture->realWidth();
        Renderer::DrawTexture(*typeTexture, x, y, (int)typeTexture->realWidth(), flagHeight, true,
                              HalfColor(mDecorationColorTopLeft, fade),
                              HalfColor(mDecorationColorTopRight, fade),
                              HalfColor(mDecorationColorBottomRight, fade),
                              HalfColor(mDecorationColorBottomLeft, fade));
        x -= mFlagMargin;
      }

    /*
     * ----------- Variable length decorations
     */

    // Regions
    if (hasFlag(decorations, RecalboxConf::GamelistDecoration::Regions))
    {
      for (int r = Regions::RegionPack::sMaxRegions; --r >= 0;)
        if (Regions::GameRegions region = data.mData->Metadata().Region().Regions[r]; region != Regions::GameRegions::Unknown)
        {
          std::shared_ptr<TextureResource>& flagTexture = mPictogramCaches.GetFlag(region, flagHeight);
          // Draw
          x -= mFlagWidth;
          Renderer::DrawTexture(*flagTexture, x, y, mFlagWidth, flagHeight, true,
                                HalfColor(mDecorationColorTopLeft, fade),
                                HalfColor(mDecorationColorTopRight, fade),
                                HalfColor(mDecorationColorBottomRight, fade),
                                HalfColor(mDecorationColorBottomLeft, fade));
          x -= mFlagMargin;
        }
    }

    // Supports
    if (hasFlag(decorations, RecalboxConf::GamelistDecoration::SupportNumber))
      if (data.mData->Metadata().HasSupportInformation())
      {
        // Right part
        std::shared_ptr<TextureResource>& rightTexture = mPictogramCaches.GetSupportRightPart(flagHeight);
        x -= (int)rightTexture->realWidth();
        Renderer::DrawTexture(*rightTexture, x, y, (int)rightTexture->realWidth(), flagHeight, true,
                              HalfColor(mDecorationColorTopLeft, fade),
                              HalfColor(mDecorationColorTopRight, fade),
                              HalfColor(mDecorationColorBottomRight, fade),
                              HalfColor(mDecorationColorBottomLeft, fade));
        // Total?
        if (data.mData->Metadata().SupportTotal() != 0)
        {
          // Draw total
          std::shared_ptr<TextureResource>& totalTexture = mPictogramCaches.GetSupportNumber(data.mData->Metadata().SupportTotal(), flagHeight);
          x -= (int)totalTexture->realWidth();
          Renderer::DrawTexture(*totalTexture, x, y, (int)totalTexture->realWidth(), flagHeight, true,
                                HalfColor(mDecorationColorTopLeft, fade),
                                HalfColor(mDecorationColorTopRight, fade),
                                HalfColor(mDecorationColorBottomRight, fade),
                                HalfColor(mDecorationColorBottomLeft, fade));
          // Need separator ?
          if (data.mData->Metadata().SupportIndex() != 0 || data.mData->Metadata().SupportSide() != SupportSides::None)
          {
            // Draw separator
            std::shared_ptr<TextureResource>& separatorTexture = mPictogramCaches.GetSupportSeparator(flagHeight);
            x -= (int)separatorTexture->realWidth();
            Renderer::DrawTexture(*separatorTexture, x, y, (int)separatorTexture->realWidth(), flagHeight, true,
                                  HalfColor(mDecorationColorTopLeft, fade),
                                  HalfColor(mDecorationColorTopRight, fade),
                                  HalfColor(mDecorationColorBottomRight, fade),
                                  HalfColor(mDecorationColorBottomLeft, fade));
          }
        }
        // Side ?
        if (data.mData->Metadata().SupportSide() != SupportSides::None)
        {
          // Draw side
          std::shared_ptr<TextureResource>& sideTexture = mPictogramCaches.GetSupportSide(data.mData->Metadata().SupportSide(), flagHeight);
          x -= (int)sideTexture->realWidth();
          Renderer::DrawTexture(*sideTexture, x, y, (int)sideTexture->realWidth(), flagHeight, true,
                                HalfColor(mDecorationColorTopLeft, fade),
                                HalfColor(mDecorationColorTopRight, fade),
                                HalfColor(mDecorationColorBottomRight, fade),
                                HalfColor(mDecorationColorBottomLeft, fade));
        }
        // Number ?
        if (data.mData->Metadata().SupportIndex() != 0)
        {
          // Draw Number
          std::shared_ptr<TextureResource>& indexTexture = mPictogramCaches.GetSupportNumber(data.mData->Metadata().SupportIndex(), flagHeight);
          x -= (int)indexTexture->realWidth();
          Renderer::DrawTexture(*indexTexture, x, y, (int)indexTexture->realWidth(), flagHeight, true,
                                HalfColor(mDecorationColorTopLeft, fade),
                                HalfColor(mDecorationColorTopRight, fade),
                                HalfColor(mDecorationColorBottomRight, fade),
                                HalfColor(mDecorationColorBottomLeft, fade));
        }
        // left part
        std::shared_ptr<TextureResource>& leftTexture = mPictogramCaches.GetSupportLeftPart(flagHeight);
        x -= (int)leftTexture->realWidth();
        Renderer::DrawTexture(*leftTexture, x, y, (int)leftTexture->realWidth(), flagHeight, true,
                              HalfColor(mDecorationColorTopLeft, fade),
                              HalfColor(mDecorationColorTopRight, fade),
                              HalfColor(mDecorationColorBottomRight, fade),
                              HalfColor(mDecorationColorBottomLeft, fade));
        //x -= mFlagMargin;
      }
  }

  // Left part
  w = Math::roundi(TextGamelist::OverlayGetLeftOffset(data, labelWidth));
  if (w != 0 && data.mData->IsHeader())
  {
    switch(((HeaderData*)data.mData)->Sort())
    {
      case FileSorts::Sorts::FileNameAscending:
      case FileSorts::Sorts::FileNameDescending:
      case FileSorts::Sorts::SystemAscending:
      case FileSorts::Sorts::SystemDescending: break;
      case FileSorts::Sorts::RatingAscending:
      case FileSorts::Sorts::RatingDescending:
      {
        int h = mHeaderStars.Height();
        int y = (int)(position.y() + ((size.y() - (float) h) / 2.f));
        mHeaderStars.Render(0, (float)y, ((HeaderData*)data.mData)->Float(), 0xFFFFFFFF);
        break;
      }
      case FileSorts::Sorts::PlayCountAscending:
      case FileSorts::Sorts::PlayCountDescending:
      case FileSorts::Sorts::TotalPlayTimeAscending:
      case FileSorts::Sorts::TotalPlayTimeDescending:
      case FileSorts::Sorts::LastPlayedAscending:
      case FileSorts::Sorts::LastPlayedDescending: break;
      case FileSorts::Sorts::PlayersAscending:
      case FileSorts::Sorts::PlayersDescending:
      {
        int playerMinMax = ((HeaderData*)data.mData)->Int();
        int playerMax = playerMinMax >> 16;
        int playerMin = playerMinMax & 0xFFFF;
        std::shared_ptr<TextureResource>& playersTexture = mPictogramCaches.GetPlayers(playerMin, playerMax, flagHeight);
        // Draw
        int h = Math::roundi(getFont()->Height());
        int y = (int)(position.y() + ((size.y() - (float) h) / 2.f));
        Renderer::DrawTexture(*playersTexture, 0, y, mFlagWidth, h, true, 0xFFFFFFFF);
        break;
      }
      case FileSorts::Sorts::DeveloperAscending:
      case FileSorts::Sorts::DeveloperDescending:
      case FileSorts::Sorts::PublisherAscending:
      case FileSorts::Sorts::PublisherDescending: break;
      case FileSorts::Sorts::GenreAscending:
      case FileSorts::Sorts::GenreDescending:
      {
        GameGenres genre = (GameGenres)((HeaderData*)data.mData)->Int();
        if (genre != GameGenres::None)
        {
          std::shared_ptr<TextureResource>& genreTexture = mPictogramCaches.GetGenre(genre, flagHeight);
          // Draw
          int h = Math::roundi(getFont()->Height());
          int y = (int) (position.y() + ((size.y() - (float) h) / 2.f));
          Renderer::DrawTexture(*genreTexture, 0, y, mFlagWidth, h, true, 0xFFFFFFFF);
        }
        break;
      }
      case FileSorts::Sorts::ReleaseDateAscending:
      case FileSorts::Sorts::ReleaseDateDescending: break;
      case FileSorts::Sorts::RegionAscending:
      case FileSorts::Sorts::RegionDescending:
      {
        Regions::RegionPack pack;
        pack.Pack = ((HeaderData*)data.mData)->Int();
        int drawn = 0;
        int y = (int) (position.y() + ((size.y() - (float) flagHeight) / 2.f));
        for (int r = Regions::RegionPack::sMaxRegions; --r >= 0;)
          if (Regions::GameRegions region = pack.Regions[r]; region != Regions::GameRegions::Unknown)
          {
            std::shared_ptr<TextureResource>& flagTexture = mPictogramCaches.GetFlag(region, flagHeight);
            // Draw
            int x = (int)position.x() + ((mFlagMargin + mFlagWidth) * drawn);
            Renderer::DrawTexture(*flagTexture, x, y, mFlagWidth, flagHeight, true,
                                  mDecorationColorTopLeft,
                                  mDecorationColorTopRight,
                                  mDecorationColorBottomRight,
                                  mDecorationColorBottomLeft);
            drawn++;
          }
        break;
      }
      default: break;
    }
  }
}

float TextGamelist::OverlayGetLeftOffset(TypedFileData const& data, int labelWidth)
{
  (void)labelWidth;
  if (data.mData->IsHeader())
    switch(((HeaderData*)data.mData)->Sort())
    {
      case FileSorts::Sorts::RatingAscending:
      case FileSorts::Sorts::RatingDescending:
      {
        mHeaderStars.ResetSize((int)getFont()->Height());
        return (float)mHeaderStars.Width() + (float)mFlagMargin;
      }
      case FileSorts::Sorts::PlayersAscending:
      case FileSorts::Sorts::PlayersDescending:
      case FileSorts::Sorts::GenreAscending:
      case FileSorts::Sorts::GenreDescending: return (float)(mFlagWidth + mFlagMargin);
      case FileSorts::Sorts::FileNameAscending:
      case FileSorts::Sorts::FileNameDescending:
      case FileSorts::Sorts::SystemAscending:
      case FileSorts::Sorts::SystemDescending:
      case FileSorts::Sorts::DeveloperAscending:
      case FileSorts::Sorts::DeveloperDescending:
      case FileSorts::Sorts::PublisherAscending:
      case FileSorts::Sorts::PublisherDescending:
      case FileSorts::Sorts::PlayCountAscending:
      case FileSorts::Sorts::PlayCountDescending:
      case FileSorts::Sorts::TotalPlayTimeAscending:
      case FileSorts::Sorts::TotalPlayTimeDescending:
      case FileSorts::Sorts::LastPlayedAscending:
      case FileSorts::Sorts::LastPlayedDescending:
      case FileSorts::Sorts::ReleaseDateAscending:
      case FileSorts::Sorts::ReleaseDateDescending: break;
      case FileSorts::Sorts::RegionAscending:
      case FileSorts::Sorts::RegionDescending:
      {
        Regions::RegionPack pack;
        pack.Pack = ((HeaderData*)data.mData)->Int();
        int regionCount = pack.Count();
        return (float)((mFlagWidth + mFlagMargin) * regionCount);
      }
      default: break;
    }
  return 0.f;
}

float TextGamelist::OverlayGetRightOffset(TypedFileData const& data, int labelWidth)
{
  (void)labelWidth;
  if (data.mData->IsHeader()) return 0.f;

  RecalboxConf::GamelistDecoration decoration = Decoration(data.mData);

  int result = 0;
  if (hasFlag(decoration, RecalboxConf::GamelistDecoration::Regions))
  {
    int regionCount = data.mData->Metadata().Region().Count();
    result += (mFlagWidth + mFlagMargin) * regionCount;
  }
  if (hasFlag(decoration, RecalboxConf::GamelistDecoration::Players))
    result += mFlagWidth + mFlagMargin;
  if (hasFlag(decoration, RecalboxConf::GamelistDecoration::Genre))
    result += mFlagWidth + mFlagMargin;
  if ((hasFlag(decoration, RecalboxConf::GamelistDecoration::SupportNumber) && data.mData->Metadata().HasSupportInformation()) ||
      hasFlag(decoration, RecalboxConf::GamelistDecoration::SupportType))
  {
    int flagHeight = Math::roundi(getFont()->Height());
    if (hasFlag(decoration, RecalboxConf::GamelistDecoration::SupportType))
    {
      if (data.mData->Metadata().SupportType() != SupportTypes::Unknown)
        result += (int) mPictogramCaches.GetSupportType(data.mData->Metadata().SupportType(), flagHeight)->realWidth();
    }
    if (hasFlag(decoration, RecalboxConf::GamelistDecoration::SupportNumber))
    {
      result += (int) mPictogramCaches.GetSupportRightPart(flagHeight)->realWidth();
      if (data.mData->Metadata().SupportTotal() != 0)
      {
        result += (int) mPictogramCaches.GetSupportNumber(data.mData->Metadata().SupportTotal(), flagHeight)->realWidth();
        if (data.mData->Metadata().SupportIndex() != 0 || data.mData->Metadata().SupportSide() != SupportSides::None)
          result += (int) mPictogramCaches.GetSupportSeparator(flagHeight)->realWidth();
      }
      if (data.mData->Metadata().SupportSide() != SupportSides::None)
        result += (int) mPictogramCaches.GetSupportSide(data.mData->Metadata().SupportSide(), flagHeight)->realWidth();
      if (data.mData->Metadata().SupportIndex() != 0)
        result += (int) mPictogramCaches.GetSupportNumber(data.mData->Metadata().SupportIndex(), flagHeight)->realWidth();
      result += (int) mPictogramCaches.GetSupportLeftPart(flagHeight)->realWidth() + mFlagMargin;
    }
  }

  return (float)result;
}

