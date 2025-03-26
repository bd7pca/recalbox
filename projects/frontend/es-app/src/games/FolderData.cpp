//
// Created by bkg2k on 24/11/18.
//

#include "FolderData.h"
#include "utils/Log.h"
#include "systems/SystemData.h"
#include "GameNameMapManager.h"
#include "GameFilesUtils.h"
#include <utils/Files.h>

#define CastFolder(f) ((FolderData*)(f))

#define LockCopy(x) Lock(); FileData::List x(mChildren); Unlock()

FolderData::~FolderData()
{
  Lock();
  for (FileData* fd : mChildren)
    delete fd;
  mChildren.Clear();
  Unlock();
  delete &mGuardian;
}

void FolderData::AddChild(FileData* file, bool lukeImYourFather)
{
  AutoGuard locker(*this);
  assert(file->Parent() == nullptr || !lukeImYourFather);
  mChildren.Add(file);
  if (lukeImYourFather)
    file->SetParent(this);
}

void FolderData::RemoveChild(const FileData* file)
{
  AutoGuard locker(*this);
  mChildren.Remove((FileData*)file);
}

bool FolderData::RemoveChildRecursively(const FileData* item)
{
  // Recurse
  AutoGuard locker(*this);
  if (mChildren.Remove((FileData*)item)) return true;
  for(FileData* fd : mChildren)
    if (fd->IsFolder())
      if (CastFolder(fd)->RemoveChildRecursively(item)) return true;
  return false;
}

void FolderData::ClearSubChildList()
{
  AutoGuard locker(*this);
  for (int i = mChildren.Count(); --i >= 0; )
  {
    const FileData* fd = mChildren[i];
    if (fd->IsFolder())
      CastFolder(fd)->ClearSubChildList();
    else
      mChildren(i) = nullptr;
  }
}

static bool IsMatching(const String& fileWoExt, const String& extension, const String& extensionList)
{
  #define sFilesPrefix "files:"
  if (!extensionList.StartsWith(LEGACY_STRING(sFilesPrefix)))
  {
    // Seek in regular extensions
    int start = 0;
    while(start < (int)extensionList.size())
    {
      int extensionPos = extensionList.Find(extension, start);
      if (extensionPos < 0) return false;
      const char* p = extensionList.data();
      char endChar = p[extensionPos + extension.size()];
      if (endChar == ' ' || endChar == 0) return true;
      start += (int)(extensionPos + extension.size());
    }
    return false;
  }

  // Seek complete files
  constexpr int sFilesPrefixLength = sizeof(sFilesPrefix) - 1;
  String file(fileWoExt); file.Append(extension).LowerCase();
  int filePos = extensionList.Find(file);
  if (filePos < 0) return false;
  const char* p = extensionList.data();
  return ((filePos == sFilesPrefixLength) || (p[filePos - 1] == ' ')) &&
         ((filePos + file.size() == extensionList.size()) || (p[filePos + file.size()] == ' '));
}

int FolderData::PopulateRecursiveFolder(RootFolderData& root, const String& originalFilteredExtensions, const String& ignoreList, FileData::StringMap& doppelgangerWatcher)
{
  int count = 0;
  Lock(); const Path folderPath(RomPath()); Unlock();
  if (!folderPath.IsDirectory())
  {
    { LOG(LogWarning) << "[FolderData] Error - folder with path \"" << folderPath.ToString() << "\" is not a directory!"; }
    return 0;
  }

  // media folder?
  if (folderPath.FilenameWithoutExtension() == "media")
    return 0;

  //make sure that this isn't a symlink to a thing we already have
  if (folderPath.IsSymLink())
  {
    // if this symlink resolves to somewhere that's at the beginning of our path, it's gonna recurse
    Path canonical = folderPath.ToCanonical();
    if (folderPath.ToString().compare(0, canonical.ToString().size(), canonical.ToChars()) == 0)
    { LOG(LogWarning) << "[FolderData] Skipping infinitely recursive symlink \"" << folderPath.ToString() << "\""; return 0; }
  }

  // Subsystem override
  String filteredExtensions = originalFilteredExtensions;
  if ((folderPath / ".system.cfg").Exists())
  {
    IniFile subSystem(folderPath / ".system.cfg", "FolderData - Extension override", false, false);
    filteredExtensions = subSystem.AsString("extensions", originalFilteredExtensions);
  }

  // special system?
  bool hasFiltering = GameNameMapManager::HasFiltering(System());
  // No extension?
  bool noExtensions = filteredExtensions.empty();

  // Keep temporary object outside the loop to avoid construction/destruction and keep memory allocated AMAP
  Path::PathList items = folderPath.GetDirectoryContent();

  HashSet<Path> blacklist;
  bool containsMultiDiskFile = GameFilesUtils::ContainsMultiDiskFile(filteredExtensions);
  if (containsMultiDiskFile)
    for(const auto& itemPath : items)
      GameFilesUtils::ExtractUselessFiles(itemPath, blacklist);

  for (Path& filePath : items)
  {
    // Get file
    String stem = filePath.FilenameWithoutExtension();
    if (stem == "gamelist") continue; // Ignore gamelist.zip/xml
    if (stem.empty()) continue;

    // Force to hide ignored files
    // Force to hide ignored files
    const String fileName = filePath.Filename();
    int p = (int)ignoreList.find(fileName);
    if (p > 0 && ignoreList[p-1] == ',')
      if (ignoreList[p + fileName.length()] == ',')
        continue;

    if (containsMultiDiskFile && blacklist.contains(filePath)) continue;

    // and Extension
    String extension = filePath.Extension().LowerCase();

    //fyi, folders *can* also match the extension and be added as games - this is mostly just to support higan
    //see issue #75: https://github.com/Aloshi/EmulationStation/issues/75
    bool isLaunchableGame = false;
    if (!filePath.IsHidden())
    {
      if ((noExtensions && filePath.IsFile()) ||
          (!extension.empty() && IsMatching(stem, extension, filteredExtensions)))
      {
        if (hasFiltering)
        {
          if (GameNameMapManager::IsFiltered(System(), stem))
            continue; // MAME Bios or Machine
        }
        // Get the key for duplicate detection. MUST MATCH KEYS USED IN Gamelist.findOrCreateFile - Always fullpath
        if (doppelgangerWatcher.find(filePath.ToString()) == doppelgangerWatcher.end())
        {
          FileData* newGame = new FileData(filePath, root);
          newGame->Meta().SetDirty();
          AddChild(newGame, true);
          doppelgangerWatcher[filePath.ToString()] = newGame;
          ++count;
        }
        isLaunchableGame = true;
      }

      //add directories that also do not match an extension as folders
      if (!isLaunchableGame && filePath.IsDirectory())
      {
        FolderData* newFolder = new FolderData(filePath, root);
        int subCount = newFolder->PopulateRecursiveFolder(root, filteredExtensions, ignoreList, doppelgangerWatcher);

        //ignore folders that do not contain games
        if (subCount != 0)
        {
          FolderData::AutoGuard locker(*newFolder);
          const String key = newFolder->RomPath().ToString();
          if (!doppelgangerWatcher.contains(key))
          {
            AddChild(newFolder, true);
            doppelgangerWatcher[key] = newFolder;
            ++count;
          }
        }
        else
          delete newFolder;
      }
    }
  }
  return count;
}

void FolderData::ExtractUselessFiles(const Path::PathList& items, FileSet& blacklist)
{
  for (const Path& filePath : items)
  {
    const String extension = filePath.Extension();
    if      (extension == ".cue") ExtractUselessFilesFromCue(filePath, blacklist);
    else if (extension == ".ccd") ExtractUselessFilesFromCcd(filePath, blacklist);
    else if (extension == ".gdi" && filePath.Size() <= sMaxGdiFileSize) ExtractUselessFilesFromGdi(filePath, blacklist);
    else if (extension == ".m3u") ExtractUselessFilesFromM3u(filePath, blacklist);
  }
}

void FolderData::ExtractUselessFilesFromCue(const Path& path, FileSet& list)
{
  String file = Files::LoadFile(path);
  for(const String& line : file.Split('\n'))
    if (line.Contains("FILE") && line.Contains("BINARY"))
      ExtractFileNameFromLine(line, list);
}

void FolderData::ExtractUselessFilesFromCcd(const Path& path, FileSet& list)
{
  String file = path.FilenameWithoutExtension();
  list.insert(file + ".cue");
  list.insert(file + ".bin");
  list.insert(file + ".sub");
  list.insert(file + ".img");
}

void FolderData::ExtractUselessFilesFromM3u(const Path& path, FileSet& list)
{
  String file = Files::LoadFile(path);
  for(String line : file.Split('\n'))
    list.insert(line.Trim('\r'));
}

void FolderData::ExtractUselessFilesFromGdi(const Path& path, FileSet& list)
{
  String file = Files::LoadFile(path);
  for(const String& line : file.Split('\n'))
    ExtractFileNameFromLine(line, list);
}

void FolderData::ExtractFileNameFromLine(const String& line, FileSet& list)
{
  // 1 check file name between double quotes
  String string;
  if (line.Extract('"', '"', string, true))
    if (string.Contains('.'))
    {
      list.insert(string);
      return;
    }
  
  // 2 check every words separated by space that contains dot
  for(const String& word : line.Split(' ', true))
    if (word.Contains("."))
      list.insert(word);
}

int FolderData::getAllFoldersRecursively(FileData::List& to) const
{
  int gameCount = 0;
  LockCopy(children);
  for (FileData* fd : children)
    if (fd->IsFolder())
    {
      to.Add(fd);
      int position = to.Count(); // TOOD: Check if the insert is necessary
      if (CastFolder(fd)->getAllFoldersRecursively(to) > 1)
        to.Insert(fd, position); // Include folders iif it contains more than one game.
    }
    else if (fd->IsGame()) ++gameCount;
  return gameCount;
}

FileData::List FolderData::GetAllFolders() const
{
  FileData::List result;
  getAllFoldersRecursively(result);
  return result;
}

void FolderData::BuildDoppelgangerMap(FileData::StringMap& doppelganger, bool includefolder) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      CastFolder(fd)->BuildDoppelgangerMap(doppelganger, includefolder);
      if (includefolder) doppelganger[fd->RomPath().ToString()] = fd;
    }
    else doppelganger[fd->RomPath().ToString()] = fd;
  }
}

bool FolderData::HasMissingHashRecursively()
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder())
    {
      if (CastFolder(fd)->HasMissingHashRecursively())
        return true;
    }
    else if (fd->IsGame())
      if (fd->Meta().RomCrc32() == 0)
        return true;
  return false;
}

void FolderData::CalculateMissingHashRecursively()
{
  LockCopy(children);
  for (FileData* fd : children)
    if (fd->IsFolder())
      CastFolder(fd)->CalculateMissingHashRecursively();
    else if (fd->IsGame())
    {
      bool needHash = LockedExpression(*fd, (fd->Meta().RomCrc32() == 0));
      if (needHash) fd->CalculateHash();
    }
}

int FolderData::getMissingHashRecursively(FileData::List& to) const
{
  int gameCount = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
      gameCount += CastFolder(fd)->getMissingHashRecursively(to);
    else if (fd->IsGame())
      if (fd->Meta().RomCrc32() == 0)
      {
        to.Add(fd);
        ++gameCount;
      }
  }
  return gameCount;
}

int FolderData::getItemsRecursively(FileData::List& to, IFilter* filter, bool includefolders) const
{
  int gameCount = 0;
  LockCopy(children);
  for (FileData* fd : children)
  {
    if (fd->IsFolder())
    {
      if (CastFolder(fd)->getItemsRecursively(to, filter, includefolders) > 1)
        if (includefolders)
          to.Add(fd); // Include folders iif it contains more than one game.
    }
    else if (fd->IsGame())
      if (filter->ApplyFilter(*fd))
      {
        to.Add(fd);
        ++gameCount;
      }
  }
  return gameCount;
}

int FolderData::getItemsRecursively(FileData::List& to, Filter includes, Filter excludes, bool includefolders) const
{
  int gameCount = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      if (CastFolder(fd)->getItemsRecursively(to, includes, excludes, includefolders) > 1)
        if (includefolders) to.Add(fd); // Include folders iif it contains more than one game.
    }
    else if (fd->IsGame())
      if (IsFiltered(fd, includes, excludes))
      {
        to.Add(fd);
        ++gameCount;
      }
  }
  return gameCount;
}

int FolderData::countItemsRecursively(IFilter* filter, bool includefolders, bool autolock) const
{
  int result = 0;
  if (autolock)
  {
    AutoGuard locker(*this);
    for (FileData* fd: mChildren)
    {
      if (fd->IsFolder())
      {
        int subCount = CastFolder(fd)->countItemsRecursively(filter, includefolders, autolock);
        if (result += subCount; subCount > 1)
          if (includefolders)
            result++; // Include folders iif it contains more than one game.
      }
      else if (fd->IsGame())
        if (filter->ApplyFilter(*fd))
          result++;
    }
  }
  else
  {
    LockCopy(children);
    for (FileData* fd: children)
    {
      if (fd->IsFolder())
      {
        int subCount = CastFolder(fd)->countItemsRecursively(filter, includefolders, autolock);
        if (result += subCount; subCount > 1)
          if (includefolders)
            result++; // Include folders iif it contains more than one game.
      }
      else if (fd->IsGame())
        if (filter->ApplyFilter(*fd))
          result++;
    }
  }
  return result;
}

int FolderData::countAllGamesAndFavoritesAndHidden(Filter excludes, int& favorites, int& hidden) const
{
  int result = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      int subCount = CastFolder(fd)->countAllGamesAndFavoritesAndHidden(excludes, favorites, hidden);
      result += subCount;
    }
    else if (fd->IsGame())
    {
      if (IsFiltered(fd, Filter::Normal | Filter::Favorite, excludes))
      {
        if (fd->Meta().Favorite()) favorites++;
        result++;
      }
      else hidden++;
    }
  }
  return result;
}

int FolderData::countItemsRecursively(Filter includes, Filter excludes, bool includefolders) const
{
  int result = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      int subCount = CastFolder(fd)->countItemsRecursively(includes, excludes, includefolders);
      result += subCount;
      if (subCount > 1)
        if (includefolders)
          result++; // Include folders iif it contains more than one game.
    }
    else if (fd->IsGame())
      if (IsFiltered(fd, includes, excludes))
        result++;
  }
  return result;
}

int FolderData::countAllRecursively() const
{
  int result = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) result += CastFolder(fd)->countAllRecursively();
    else if (fd->IsGame()) result++;
  return result;
}

bool FolderData::HasGame() const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsGame() || (fd->IsFolder() && CastFolder(fd)->HasGame()))
      return true;
  return false;
}

bool FolderData::HasVisibleGame(FileData::TopLevelFilter filter) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if ((fd->IsGame() && fd->IsDisplayable(filter)) || (fd->IsFolder() && CastFolder(fd)->HasVisibleGame(filter)))
      return true;
  return false;
}

bool FolderData::HasScrapableGame() const
{
  if (TopAncestor().ReadOnly() || TopAncestor().PreInstalled()) return false;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if ( (fd->IsGame()) || (fd->IsFolder() && CastFolder(fd)->HasScrapableGame()))
      return true;
  return false;
}

bool FolderData::HasTateGame() const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if ( (fd->IsGame() && (fd->Meta().Rotation() == RotationType::Left || fd->Meta().Rotation() == RotationType::Right)) ||
         (fd->IsFolder() && CastFolder(fd)->HasTateGame()))
      return true;
  return false;
}

bool FolderData::HasVisibleGameWithVideo(TopLevelFilter filter) const
{
  LockCopy(children);
  for (FileData* fd : children)
    if (fd->IsGame() && !fd->IsDisplayable(filter))
    {
      fd->Lock(); Path video(fd->Meta().Video()); fd->Unlock();
      if (!video.IsEmpty() && video.Exists()) return true;
    }
    else if (fd->IsFolder() && CastFolder(fd)->HasVisibleGameWithVideo(filter)) return true;
  return false;
}

bool FolderData::HasFilteredItemsRecursively(IFilter* filter) const
{
  LockCopy(children);
  for (FileData* fd : children)
    if (fd->IsFolder())
    {
      if (CastFolder(fd)->HasFilteredItemsRecursively(filter))
        return true;
    }
    else if (fd->IsGame())
      if (filter->ApplyFilter(*fd))
        return true;
  return false;
}

int FolderData::getItems(FileData::List& to, Filter includes, Filter excludes, bool includefolders) const
{
  int gameCount = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      FolderData* folder = CastFolder(fd);
      // Seek for isolated file
      FileData* isolatedFile = nullptr;
      folder->Lock();
      while ((folder->ChildrenCount() == 1) && folder->FirstChild()->IsFolder())
      {
        folder->Unlock();
        folder = CastFolder(folder->FirstChild());
        folder->Lock();
      }
      if (folder->ChildrenCount() == 1)
      {
        FileData* item = folder->FirstChild();
        if (item->IsGame())
          if (IsFiltered(fd, includes, excludes))
            isolatedFile = item;
      }
      folder->Unlock();
      if (isolatedFile != nullptr) to.Add(isolatedFile);
      else if (includefolders)
        if (folder->countItems(includes, excludes, includefolders ) > 0) // Only add if it contains at leas one game
          to.Add(fd);
    }
    else if(IsFiltered(fd, includes, excludes))
    {
      to.Add(fd);
      gameCount++;
    }
  }
  return gameCount;
}

int FolderData::countItems(Filter includes, Filter excludes, bool includefolders) const
{
  int result = 0;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      FolderData* folder = CastFolder(fd);
      // Seek for isolated file
      FileData* isolatedFile = nullptr;
      folder->Lock();
      while((folder->ChildrenCount() == 1) && folder->FirstChild()->IsFolder())
      {
        folder->Lock();
        folder = CastFolder(folder->FirstChild());
        folder->Unlock();
      }
      if (folder->ChildrenCount() == 1)
      {
        FileData* item = folder->FirstChild();
        if (item->IsGame())
        {
          if(IsFiltered(fd, includes, excludes))
            isolatedFile = item;
        }
      }
      folder->Unlock();
      if (isolatedFile != nullptr) result++;
      else
        if (includefolders)
          if (folder->countItems(includes, excludes, includefolders) > 0) // Only add if it contains at leas one game
            result++;
    }
    else if (fd->IsGame())
    {
      if (IsFiltered(fd, includes, excludes))
        result++;
    }
  }
  return result;
}

void FolderData::ParseAllItems(IParser& parser, bool autolock)
{
  if (autolock)
  {
    AutoGuard locker(*this);
    for (FileData* fd : mChildren)
    {
      parser.Parse(*fd);
      if (fd->IsFolder()) CastFolder(fd)->ParseAllItems(parser, autolock);
    }
    return;
  }
  LockCopy(children);
  for (FileData* fd : children)
  {
    parser.Parse(*fd);
    if (fd->IsFolder()) CastFolder(fd)->ParseAllItems(parser, autolock);
  }
}

bool FolderData::IsFiltered(FileData* fd, FileData::Filter includes, FileData::Filter excludes)
{
  fd->CheckLock();
  Filter currentIncludes = Filter::None;
  if (fd->Meta().Favorite())                         currentIncludes |= Filter::Favorite;
  if (currentIncludes == 0)                          currentIncludes = Filter::Normal;

  Filter currentExcludes = Filter::None;
  if (fd->Meta().Hidden())                           currentExcludes |= Filter::Hidden;
  if (fd->Meta().NoGame())                           currentExcludes |= Filter::NoGame;
  if (!fd->Meta().LatestVersion())                   currentExcludes |= Filter::NotLatest;
  if (fd->TopAncestor().PreInstalled())              currentExcludes |= Filter::PreInstalled;
  if (!fd->System().IncludeAdultGames() &&
      fd->Meta().Adult())                            currentExcludes |= Filter::Adult;
  if (fd->Meta().GenreId() == GameGenres::Board ||
      fd->Meta().GenreId() == GameGenres::Trivia ||
      fd->Meta().GenreId() == GameGenres::Casino)    currentExcludes |= Filter::Board;
  if (!RotationUtils::IsTate(fd->Meta().Rotation())) currentExcludes |= Filter::Yoko;
  if (fd->Meta().PlayerMax() < 3)                    currentExcludes |= Filter::OneAndTwoPlayers;
  if (RotationUtils::IsTate(fd->Meta().Rotation()))  currentExcludes |= Filter::Tate;

  return ((currentIncludes & includes) != 0 && (currentExcludes & excludes) == 0);
}

bool FolderData::LookupGame(const FileData* game) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd == game) return true;
    if (fd->IsFolder())
      if (CastFolder(fd)->LookupGame(game))
        return true;
  }
  return false;
}

FileData* FolderData::LookupGame(const String& item, SearchAttributes attributes, const String& path) const
{
  // Recursively look for the game in subfolders too
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->IsFolder())
    {
      FolderData* folder = CastFolder(fd);
      FileData* result = folder->LookupGame(item, attributes, path);
      if (result != nullptr)
        return result;
    }
    else
    {
      Path filePath(fd->RomPath());
      String filename = path.empty() ? filePath.ToString() : path + '/' + filePath.Filename();

      if ((attributes & SearchAttributes::ByHash) != 0 && fd->Meta().RomCrc32AsString() == item) return fd;
      if ((attributes & SearchAttributes::ByNameWithExt) != 0 && strcasecmp(filename.c_str(), item.c_str()) == 0) return fd;
      if ((attributes & SearchAttributes::ByName) != 0)
        if (strcasecmp((path.empty() ? filePath.FilenameWithoutExtension() : path + '/' + filePath.FilenameWithoutExtension()).c_str(), item.c_str()) == 0)
          return fd;
    }
  }
  return nullptr;
}

FileData* FolderData::LookupGameByFilePath(const String& filepath) const
{
  // Recursively look for the game in subfolders too
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder())
    {
      FolderData* folder = CastFolder(fd);
      FileData* result = folder->LookupGameByFilePath(filepath);
      if (result != nullptr)
        return result;
    }
    else
      if (filepath == fd->RomPath().ToString())
        return fd;

  return nullptr;
}

FileData* FolderData::LookupGameByCRC32(int crc32) const
{
  if (crc32 == 0) return nullptr;
  // Recursively look for the game in subfolders too
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder())
    {
      FolderData* folder = CastFolder(fd);
      FileData* result = folder->LookupGameByCRC32(crc32);
      if (result != nullptr)
        return result;
    }
    else
      if (crc32 == fd->Meta().RomCrc32())
        return fd;

  return nullptr;
}

void FolderData::Sort(FileData::List& items, FileSorts::Comparer comparer, bool ascending)
{
  if (items.Count() > 1)
  {
    if (ascending)
      QuickSortAscending(items, 0, items.Count() - 1, comparer);
    else
      QuickSortDescending(items, 0, items.Count() - 1, comparer);
  }
}

void FolderData::QuickSortAscending(FileData::List& items, int low, int high, FileSorts::Comparer comparer)
{
  int Low = low;
  int High = high;
  const FileData& pivot = *items[(Low + High) >> 1];
  do
  {
    while((*comparer)(*items[Low] , pivot) < 0) Low++;
    while((*comparer)(*items[High], pivot) > 0) High--;
    if (Low <= High)
    {
      FileData* Tmp = items[Low]; items(Low) = items[High]; items(High) = Tmp;
      Low++; High--;
    }
  }while(Low <= High);
  if (High > low) QuickSortAscending(items, low, High, comparer);
  if (Low < high) QuickSortAscending(items, Low, high, comparer);
}

void FolderData::QuickSortDescending(FileData::List& items, int low, int high, FileSorts::Comparer comparer)
{
  int Low = low;
  int High = high;
  const FileData& pivot = *items[(Low + High) >> 1];
  do
  {
    while((*comparer)(*items[Low] , pivot) > 0) Low++;
    while((*comparer)(*items[High], pivot) < 0) High--;
    if (Low <= High)
    {
      FileData* Tmp = items[Low]; items(Low) = items[High]; items(High) = Tmp;
      Low++; High--;
    }
  }while(Low <= High);
  if (High > low) QuickSortDescending(items, low, High, comparer);
  if (Low < high) QuickSortDescending(items, Low, high, comparer);
}

bool FolderData::Contains(const FileData* item, bool recurse) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if ((fd->IsFolder()) && recurse)
      if (Contains(fd, true)) return true;
    if (fd == item) return true;
  }
  return false;
}

FileData::List FolderData::GetFilteredItemsRecursively(IFilter* filter, bool includefolders) const
{
  FileData::List result;
  result.Reserve(countItemsRecursively(Filter::All, System().Excludes(), includefolders)); // Allocate once
  getItemsRecursively(result, filter, includefolders);

  return result;
}

FileData::List FolderData::GetAllItemsRecursively(bool includefolders, Filter excludes) const
{
  FileData::List result;
  result.Reserve(countItemsRecursively(Filter::All, excludes, includefolders)); // Allocate once
  getItemsRecursively(result, Filter::All, excludes, includefolders);

  return result;
}

FileData::List FolderData::GetAllItems(bool includefolders, Filter excludes) const
{
  FileData::List result;
  result.Reserve(countItems(Filter::All, excludes, includefolders)); // Allocate once
  getItems(result, Filter::All, excludes ,includefolders);

  return result;
}

bool FolderData::IsDirty() const
{
  if (TopAncestor().HasDeletedChildren()) return true;
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
  {
    if (fd->Meta().IsDirty()) return true;
    if (fd->IsFolder() && CastFolder(fd)->IsDirty()) return true;
  }
  return false;
}

int FolderData::GetItemsRecursivelyTo(FileData::List& to, FileData::Filter includes, FileData::Filter excludes, bool includefolders) const
{
  if (IsTopMostRoot())
  {
    int count = 0;
    for (const RootFolderData* root : ((RootFolderData*) this)->SubRoots())
      count += root->getItemsRecursively(to, includes, excludes, includefolders);
    return count;
  }

  return getItemsRecursively(to, includes, excludes, includefolders);
}

int FolderData::GetItemsTo(FileData::List& to, FileData::Filter includes, FileData::Filter excludes, bool includefolders) const
{
  if (IsTopMostRoot())
  {
    int count = 0;
    for (const RootFolderData* root : ((RootFolderData*) this)->SubRoots())
      count += root->getItems(to, includes, excludes, includefolders);
    return count;
  }

  return getItems(to, includes, excludes, includefolders);
}

void FolderData::LookupGamesFromPath(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->LookupGamesFromPath(index, games);
    else if (fd->Meta().IsMatchingFileIndex(index.Index))
      games.Add(fd);
}

void FolderData::LookupGamesFromName(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->LookupGamesFromName(index, games);
    else if (fd->Meta().IsMatchingNameIndex(index.Index))
      games.Add(fd);
}

//void FolderData::LookupGamesFromAliases(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
//{
//  for(FileData* game : mChildren)
//    if (game->IsFolder()) CastFolder(game)->LookupGamesFromAliases(index, games);
//    else if (game->Metadata().IsMatchingAliasIndex(index.Index))
//      games.Add(game);
//}

//void FolderData::LookupGamesFromLicences(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
//{
//  for(FileData* game : mChildren)
//    if (game->IsFolder()) CastFolder(game)->LookupGamesFromLicences(index, games);
//    else if (game->Metadata().IsMatchingLicencesIndex(index.Index))
//      games.Add(game);
//}

void FolderData::LookupGamesFromDescription(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->LookupGamesFromDescription(index, games);
    else if (fd->Meta().IsMatchingDescriptionIndex(index.Index))
      games.Add(fd);
}

void FolderData::LookupGamesFromDeveloper(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->LookupGamesFromDeveloper(index, games);
    else if (fd->Meta().IsMatchingDeveloperIndex(index.Index))
      games.Add(fd);
}

void
FolderData::LookupGamesFromPublisher(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->LookupGamesFromPublisher(index, games);
    else if (fd->Meta().IsMatchingPublisherIndex(index.Index))
      games.Add(fd);
}

void FolderData::LookupGamesFromAll(const MetadataStringHolder::IndexAndDistance& index, FileData::List& games) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->LookupGamesFromAll(index, games);
    else switch ((FastSearchContext) index.Context)
    {
      case FastSearchContext::Path: if (fd->Meta().IsMatchingFileIndex(index.Index)) games.Add(fd); break;
      case FastSearchContext::Name: if (fd->Meta().IsMatchingNameIndex(index.Index)) games.Add(fd); break;
      case FastSearchContext::Description: if (fd->Meta().IsMatchingDescriptionIndex(index.Index)) games.Add(fd); break;
      case FastSearchContext::Developer: if (fd->Meta().IsMatchingDeveloperIndex(index.Index)) games.Add(fd); break;
      case FastSearchContext::Publisher: if (fd->Meta().IsMatchingPublisherIndex(index.Index)) games.Add(fd); break;
      case FastSearchContext::All:
      case FastSearchContext::Licences :
      default: break;
    }
}

void FolderData::BuildFastSearchSeriesPath(FolderData::FastSearchItemSerie& into) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->BuildFastSearchSeriesPath(into);
    else into.Set(fd, fd->Meta().FileIndex());
}

void FolderData::BuildFastSearchSeriesName(FolderData::FastSearchItemSerie& into) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->BuildFastSearchSeriesName(into);
    else  into.Set(fd, !fd->Meta().Aliases().empty() ? fd->Meta().AliasesIndex() : fd->Meta().NameIndex());
}

void FolderData::BuildFastSearchSeriesLicences(FolderData::FastSearchItemSerie& into) const
{
  AutoGuard locker(*this);
  for(const FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->BuildFastSearchSeriesLicences(into);
    else into.Set(fd, fd->Meta().LicencesIndex());
}

void FolderData::BuildFastSearchSeriesDescription(FolderData::FastSearchItemSerie& into) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->BuildFastSearchSeriesDescription(into);
    else into.Set(fd, fd->Meta().DescriptionIndex());
}

void FolderData::BuildFastSearchSeriesDeveloper(FolderData::FastSearchItemSerie& into) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->BuildFastSearchSeriesDeveloper(into);
    else into.Set(fd, fd->Meta().DeveloperIndex());
}

void FolderData::BuildFastSearchSeriesPublisher(FolderData::FastSearchItemSerie& into) const
{
  AutoGuard locker(*this);
  for (FileData* fd : mChildren)
    if (fd->IsFolder()) CastFolder(fd)->BuildFastSearchSeriesPublisher(into);
    else into.Set(fd, fd->Meta().PublisherIndex());
}

std::random_device FolderData::sRandomDevice;
std::mt19937 FolderData::sRandomGenerator(sRandomDevice());

void FolderData::Shuffle(FileData::List& list)
{
  // Initialize randomize
  std::uniform_int_distribution<int> randomizer(0, list.Count() - 1);
  for(int i = list.Count(); --i >= 0;)
  {
    int j = randomizer(sRandomGenerator);
    list.Swap(i, j);
  }
}
