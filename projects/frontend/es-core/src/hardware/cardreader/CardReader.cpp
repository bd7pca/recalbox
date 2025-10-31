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

CardReader::CardReader(CardReaderListener* listener) :
    StaticLifeCycleControler<CardReader>("CardReader"),
    mSender(*this)

{
  mListener = listener;
  mLastAvailable = IsAvailable();
  mLastCardPlugged = IsCardPlugged();
  systemUUID = CurrentCardSystemUUID();
  romPath = CurrentCardRomPath();
  if (mLastAvailable)
    Start("cardReader");
}

void CardReader::Run()
{
  while (IsRunning())
  {
    Sleep(1000);

    if (mLastAvailable && !IsAvailable())
    {
      mLastAvailable = false;
      mLastCardPlugged = false;
      if (GameRunner::IsGameRunning())
        mListener->CardPlugged();
      else
        mSender.Send();
      continue;
    }

    bool cardPlugged = IsCardPlugged();
    if (mLastCardPlugged && !cardPlugged)
    {
      mLastCardPlugged = false;
      if (GameRunner::IsGameRunning())
        mListener->CardPlugged();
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
    mListener->CardPlugged();
  else if (mLastCardPlugged)
    mListener->CardPlugged(romPath, systemUUID);
}

bool CardReader::IsAvailable() const
{
  bool exists = Path(FILE_AVAILABLE).Exists();
  String content = Files::LoadFile(Path(FILE_AVAILABLE));

  return exists && content == "true";
}

bool CardReader::IsCardPlugged() const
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

String CardReader::CurrentCardRomPath()
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return "";
  String boot = RecalboxConf::Instance().GetCardBoot("card", GetCardUUIDString());
  String::List pathAndSystemUUID = boot.Split("||");
  if (pathAndSystemUUID.size() != 2)
    return "";
  return pathAndSystemUUID[1];
}

String CardReader::CurrentCardSystemUUID()
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return "";
  String boot = RecalboxConf::Instance().GetCardBoot("card", GetCardUUIDString());
  String::List pathAndSystemUUID = boot.Split("||");
  if (pathAndSystemUUID.size() != 2)
    return "";
  return pathAndSystemUUID[0];
}

void CardReader::DeleteGameForCard()
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return;
  RecalboxConf::Instance().SetCardBoot("card", GetCardUUIDString(), "").Save();
}

void CardReader::SetGameForCard(String gamePath, String systemUUID)
{
  if (!IsCardPlugged() || GetCardUUIDString().empty())
    return;
  String boot(systemUUID);
  boot.Append("||").Append(gamePath);
  RecalboxConf::Instance().SetCardBoot("card", GetCardUUIDString(), boot).Save();
}

bool CardReader::ShouldAutorunGame()
{
  return !CurrentCardSystemUUID().empty() && !CurrentCardRomPath().empty();
}
