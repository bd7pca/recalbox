//
// Created by bkg2k on 07/03/24.
//

#include "PictogramCaches.h"

std::shared_ptr<TextureResource>& PictogramCaches::GetFlag(Regions::GameRegions region, int height)
{
  Mutex::AutoLock lock(mLocker);
  std::shared_ptr<TextureResource>* flag = mRegionToTextures.try_get(region);
  if (flag == nullptr)
  {
    // Load flag
    std::shared_ptr<TextureResource> texture = TextureResource::get(Path(":/regions/" + Regions::GameRegionsFromEnum(region) + ".svg"), false, true, true);
    texture->rasterizeAt(0, height);
    mRegionToTextures.insert(region, texture);
    flag = mRegionToTextures.try_get(region);
  }
  return *flag;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetGenre(GameGenres genre, int height)
{
  Mutex::AutoLock lock(mLocker);
  std::shared_ptr<TextureResource>* ptexture = mGenreToTextures.try_get(genre);
  if (ptexture == nullptr)
  {
    // Load genre
    std::shared_ptr<TextureResource> texture = TextureResource::get(Path(String(Genres::GetResourcePath(genre).ToString()).Replace("/genre/", "/genreflags/")), false, true, true);
    texture->rasterizeAt(0, height);
    mGenreToTextures.insert(genre, texture);
    ptexture = mGenreToTextures.try_get(genre);
  }
  return *ptexture;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetPlayers(int playermin, int playermax, int height)
{
  // Some control first
  if (playermin == 0xFFFF) { playermin = playermax; playermax = 0; }
  playermin = Math::clampi(playermin, 1, 12);
  playermax = Math::clampi(playermax, 1, 13);
  if (playermax < playermin && playermax != 0) playermax = playermin;

  int playerMinMax = (playermin << 16) | playermax;
  std::shared_ptr<TextureResource>* pPlayers = mPlayersToTextures.try_get(playerMinMax);
  if (pPlayers == nullptr)
  {
    String resourceName(":/players/");
    resourceName.Append(playermin);
    if (playermin != playermax)
    {
      if (playermax <= 12) resourceName.Append("to").Append(playermax);
      else resourceName.Append("plus");
    }
    resourceName.Append(".svg");
    if (!ResourceManager::fileExists(Path(resourceName)))
      printf("\n");
    // Load players
    std::shared_ptr<TextureResource> texture = TextureResource::get(Path(resourceName), false, true, true);
    texture->rasterizeAt(0, height);
    mPlayersToTextures.insert(playerMinMax, texture);
    pPlayers = mPlayersToTextures.try_get(playerMinMax);
  }
  return *pPlayers;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetSupportLeftPart(int height)
{
  if (mSupportLeft == nullptr)
  {
    mSupportLeft = TextureResource::get(Path(":/supports/first.svg"), false, true, true);
    mSupportLeft->rasterizeAt(0, height);
  }
  return mSupportLeft;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetSupportRightPart(int height)
{
  if (mSupportRight == nullptr)
  {
    mSupportRight = TextureResource::get(Path(":/supports/last.svg"), false, true, true);
    mSupportRight->rasterizeAt(0, height);
  }
  return mSupportRight;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetSupportSeparator(int height)
{
  if (mSupportSeparator == nullptr)
  {
    mSupportSeparator = TextureResource::get(Path(":/supports/separator.svg"), false, true, true);
    mSupportSeparator->rasterizeAt(0, height);
  }
  return mSupportSeparator;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetSupportSide(SupportSides side, int height)
{
  std::shared_ptr<TextureResource>* pSide = mSupportSideToTextures.try_get(side);
  if (pSide == nullptr)
  {
    String name;
    switch(side)
    {
      case SupportSides::None: break;
      case SupportSides::A: name = "A"; break;
      case SupportSides::B: name = "B"; break;
    }
    std::shared_ptr<TextureResource> texture = TextureResource::get(Path(String(":/supports/").Append(name).Append(".svg")), false, true, true);
    texture->rasterizeAt(0, height);
    mSupportSideToTextures[side] = texture;
    pSide = mSupportSideToTextures.try_get(side);
  }
  return *pSide;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetSupportNumber(int number, int height)
{
  std::shared_ptr<TextureResource>* pNumber = mSupportNumberToTextures.try_get(number);
  if (pNumber == nullptr)
  {
    std::shared_ptr<TextureResource> texture = TextureResource::get(Path(String(":/supports/").Append(number).Append(".svg")), false, true, true);
    texture->rasterizeAt(0, height);
    mSupportNumberToTextures[number] = texture;
    pNumber = mSupportNumberToTextures.try_get(number);
  }
  return *pNumber;
}

std::shared_ptr<TextureResource>& PictogramCaches::GetSupportType(SupportTypes type, int height)
{
  std::shared_ptr<TextureResource>* pSide = mSupportTypeToTextures.try_get(type);
  if (pSide == nullptr)
  {
    String name;
    switch(type)
    {
      case SupportTypes::Unknown: break;
      case SupportTypes::Cartridge: name = "cart"; break;
      case SupportTypes::CD: name = "cd"; break;
      case SupportTypes::HDD: name = "hdd"; break;
      case SupportTypes::FilesAndFolders: name = "file"; break;
      case SupportTypes::Tape: name = "k7"; break;
      case SupportTypes::QuickDisk: name = "qd"; break;
      case SupportTypes::Floppy3: name = "disk3"; break;
      case SupportTypes::Floppy35: name = "disk35"; break;
      case SupportTypes::Floppy525: name = "disk525"; break;
      case SupportTypes::PCB: name = "pcb"; break;
    }
    std::shared_ptr<TextureResource> texture = TextureResource::get(Path(String(":/supports/types/").Append(name).Append(".svg")), false, true, true);
    texture->rasterizeAt(0, height);
    mSupportTypeToTextures[type] = texture;
    pSide = mSupportTypeToTextures.try_get(type);
  }
  return *pSide;
}
