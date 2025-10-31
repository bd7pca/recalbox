//
// Created by digitallumberjack on 26/10/25.
//

#pragma once

#include <utils/cplusplus/StaticLifeCycleControler.h>

#include "CardReaderListener.h"
#include "utils/os/system/Thread.h"
#include "utils/sync/SyncMessageSender.h"


class CardReader : public StaticLifeCycleControler<CardReader>, public Thread
                 , public ISyncMessageReceiver<void>
{
public:

  explicit CardReader(CardReaderListener * listener);

  void Run() final;
  [[nodiscard]] bool IsAvailable() const;
  [[nodiscard]] bool IsCardPlugged() const;
  [[nodiscard]] String GetCardId();
  [[nodiscard]] String GetCardUUIDString();

  [[nodiscard]] bool ShouldAutorunGame();

  [[nodiscard]] String CurrentCardRomPath();
  [[nodiscard]] String CurrentCardSystemUUID();

  void DeleteGameForCard();
  void SetGameForCard(String string, String guid);

  void ReceiveSyncMessage() final;

private:
  CardReaderListener * mListener;
  bool mLastAvailable;
  bool mLastCardPlugged;
  SyncMessageSender<void> mSender;
  String systemUUID;
  String romPath;


};
