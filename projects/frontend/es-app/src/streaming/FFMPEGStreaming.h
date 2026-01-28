//
// Created by digitallumberjack on 28/01/2026.
//

#ifndef EMULATIONSTATION_ALL_FFMPEGSTREAMING_H
#define EMULATIONSTATION_ALL_FFMPEGSTREAMING_H

#include "RecalboxConf.h"

class FFMPEGStreaming
{
  public:
  explicit FFMPEGStreaming(RecalboxConf& conf);

  void Stream();
  void Stop();

  private:
  RecalboxConf& mConf;
};


#endif // EMULATIONSTATION_ALL_FFMPEGSTREAMING_H
