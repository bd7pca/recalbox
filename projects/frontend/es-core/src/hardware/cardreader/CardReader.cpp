//
// Created by digitallumberjack on 26/10/25.
//

#include "CardReader.h"

#include "RecalboxConf.h"
#include "emulators/run/GameRunner.h"
#include "utils/Files.h"
#include "utils/Log.h"

#define FILE_DIR "/sys/kernel/recalbox-card-reader/"
//#define FILE_DIR "/recalbox/share/system/recalbox-card-reader/"

#define FILE_AVAILABLE FILE_DIR"available"
#define FILE_PLUGGED FILE_DIR"plugged"
#define FILE_ID FILE_DIR"uuid"
#define ASSOCIATION FILE_DIR"association"
#define RESET_CARD FILE_DIR"reset_card"
#define FILE_CRVERSION FILE_DIR"firmware_version"
#define FILE_MODVERSION FILE_DIR"module_version"

const String CardReader::VideoPath = "/recalbox/system/resources/cardreader/";

const CardReader::Association CardReader::Association::Empty = Association("","");

CardReader::CardReader(CardReaderListener* listener) :
    StaticLifeCycleControler<CardReader>("CardReader"),
    mListener(listener), updating(false), mLastAvailable(IsAvailable()), mLastCardPlugged(IsCardPlugged()), mSender(*this)
{
  systemUUID = CurrentCardSystemUUID();
  romPath = CurrentCardRomPath();
  if (mLastAvailable)
    Start("cardReader");
}

void CardReader::Run()

{
  {
    RecalboxConf* conf = &RecalboxConf::Instance();
    LOG(LogInfo) << "[CardReader] CardReader available, firmware version(" << GetCardReaderVersion() << "), plugged("
    << (IsCardPlugged() ? "true" : "false") << "), card uuid(" << GetCardUUIDString()
    << "), card association(" << CurrentAssociation().systemUUID << "||" << CurrentAssociation().game
    << "), will boot on game(" << (ShouldBootOnGame() ? "true" : "false")
    << "), ConsoleMode(" << (conf->GetCRConsoleMode() ? "true" : "false")
    << "), ConsoleModeExit(" << conf->GetCRConsoleModeExit()
    << "), ConsoleModeVideo(" << conf->GetCRConsoleModeVideo()
    << "), ConsoleModeSound(" << conf->GetCRConsoleModeSound()
    << "), ";
  }

  while (IsRunning())
  {
    Sleep(1000);

    if (mLastAvailable && !IsAvailable())
    {
      mLastAvailable = false;
      mLastCardPlugged = false;
      if (GameRunner::IsGameRunning())
        mListener->CardUnplugged();
      else
        mSender.Send();
      continue;
    }

    bool cardPlugged = IsCardPlugged();
    if (mLastCardPlugged && !cardPlugged)
    {
      mLastCardPlugged = false;
      if (GameRunner::IsGameRunning())
        mListener->CardUnplugged();
      else
        mSender.Send();
      continue;
    }

    if (!mLastCardPlugged && cardPlugged)
    {
      systemUUID = CurrentCardSystemUUID();
      romPath = CurrentCardRomPath();
      mLastCardPlugged = true;
      if (GameRunner::IsGameRunning())
        mListener->CardPlugged(romPath, systemUUID);
      else
        mSender.Send();
    }
  }
}

void CardReader::ReceiveSyncMessage()
{
  if (!mLastAvailable || !mLastCardPlugged)
    mListener->CardUnplugged();
  else if (mLastCardPlugged)
    mListener->CardPlugged(romPath, systemUUID);
}

bool CardReader::IsAvailable()
{
  String available = Files::LoadFile(Path(FILE_AVAILABLE));
  updating = available == "updating";
  return updating || available == "true";
}

bool CardReader::IsCardPlugged()
{
  return IsAvailable() && Path(FILE_PLUGGED).Exists() && Files::LoadFile(Path(FILE_PLUGGED)) == "true";
}

String CardReader::GetCardId()
{
  return Files::LoadFile(Path(FILE_ID));
}

String CardReader::GetCardUUIDString()
{
  String uuid = Files::LoadFile(Path(FILE_ID));
  if (uuid.empty() || uuid == "0")
    return "";
  return uuid;
}

CardReader::Association CardReader::CurrentAssociation()
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return Association::Empty;
  String gameAndSystem = Files::LoadFile(Path(ASSOCIATION));
  String::List pathAndSystemUUID = gameAndSystem.Split("||");
  if (gameAndSystem.StartsWith("none") || pathAndSystemUUID.size() != 2)
    return Association::Empty;
  return Association(pathAndSystemUUID[1], pathAndSystemUUID[0]);
}

String CardReader::CurrentCardRomPath()
{
  return CurrentAssociation().game;
}

String CardReader::CurrentCardSystemUUID()
{
  return CurrentAssociation().systemUUID;
}

void CardReader::DeleteGameForCard()
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return;
  Files::WriteToFile(Path(RESET_CARD), "reset", 0);
}

void CardReader::SetGameForCard(const String& gamePath, const String& systemUUID)
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return;
  String boot(systemUUID);
  boot.Append("||").Append(gamePath);
  { LOG(LogDebug) << "[CardReader] Associate " << boot; }

  Files::WriteToFile(Path(ASSOCIATION), boot, 0);
}

bool CardReader::ShouldBootOnGame()
{
  return !CurrentCardSystemUUID().empty() && !CurrentCardRomPath().empty();
}

String CardReader::GetCardReaderVersion()
{
  String version = Files::LoadFile(Path(FILE_CRVERSION));
  return version;
}

String CardReader::GetModuleVersion()
{
  String version = Files::LoadFile(Path(FILE_MODVERSION));
  return version;
}

bool CardReader::ConsoleMode()
{
  return RecalboxConf::Instance().GetCRConsoleMode() && IsAvailable();
}