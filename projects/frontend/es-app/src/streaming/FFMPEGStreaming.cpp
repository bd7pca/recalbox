//
// Created by digitallumberjack on 28/01/2026.
//

#include "FFMPEGStreaming.h"

FFMPEGStreaming::FFMPEGStreaming(RecalboxConf& conf) : mConf(conf) {}

void FFMPEGStreaming::Stream()
{
  if (mConf.GetStreamingEnabled())
  {
    String command("(sleep 1 && /usr/bin/ffmpegstream)&");
    system(command.c_str());
  }
}

void FFMPEGStreaming::Stop()
{
  if (mConf.GetStreamingEnabled())
    system("killall -9 ffmpeg");
}
