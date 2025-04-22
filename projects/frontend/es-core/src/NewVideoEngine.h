//
// Created by bkg2k on 14/05/19.
//
#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#include <utils/os/system/Thread.h>
#include <utils/os/system/Mutex.h>
#include <utils/os/system/Signal.h>
#include <utils/cplusplus/StaticLifeCycleControler.h>
#include <SDL_system.h>
#include <resources/TextureData.h>

extern "C"
{
#include <libavfilter/avfilter.h>        // libavfilter-dev
#include <libavformat/avformat.h>        // libavformat-dev
#include <libavcodec/avcodec.h>          // libavformat-dev
#include <libavdevice/avdevice.h>        // libavdevice-dev
#include <libavutil/imgutils.h>          // libavutil-dev
#include <libswresample/swresample.h>    // libavformat-dev
#include <libswscale/swscale.h>          // libavfilter-dev
}

class NewVideoEngine : private Thread
{
  public:
    static constexpr int sMaxTimeBetweenHeartbeat = 30;

    /*!
     * @brief Default constructor
     */
    NewVideoEngine();

    /*!
     * @brief Destructor
     */
    ~NewVideoEngine() override
    {
      StopVideo();
    }

    /*!
     * @brief Start playing a video file
     * If a video is already playing, a call to stop is performed playing the new video
     * @param videopath Path to the video file ot play
     */
    void PlayVideo(const Path& videopath, bool decodeAudio = false);

    /*!
     * @brief Stop the currently playing video file.
     * Does nothing if no file is actually playing
     */
    void StopVideo();

    /*!
     * @brief Reset heartbeat timer
     * If the heartbeat timer is not reset within 30ms, the video player stops and wait for a new heatbeet
     */
    void Heartbeat()
    {
      if (mHeartbeat.GetMilliSeconds() >= sMaxTimeBetweenHeartbeat)
        mUnfreezeSignal.Fire();
      mHeartbeat.Initialize(0);
    }

    //! Check if the video is playing
    [[nodiscard]] bool IsPlaying() const { return mVideoIsPlaying; }

    /*!
     * @brief Return true if the engine is in idle state
     * @return True if in idle state, false otherwise
     */
    [[nodiscard]] int GetVideoDurationMs() const { return mVideoIsPlaying ? mContext.TotalTime : 0; }

    /*!
     * @brief Get current image of the current playing video
     * This must be called fr
     * @return TextureData containing last image
     */
    TextureData& GetDisplayableFrame();

    //! Lock texture for thread safety
    void AquireTexture() { mTextureSyncer.Lock(); }

    //! Release texture
    void ReleaseTexture() { mTextureSyncer.UnLock(); }

  private:
    /*!
     * @brief Small packet queue
     */
    class AudioPacketQueue
    {
      private:
        Mutex mMutex;

        //! First paquet
        AVPacketList* First;
        //! Last paquet
        AVPacketList* Last;
        //! Packet count
        int Count;
        //! Packet size
        int Size;

      public:
        /*!
         * @brief Constructor
         */
        AudioPacketQueue()
          : First(nullptr)
          , Last(nullptr)
          , Count(0)
          , Size(0)
        {
        }

        void Reset()
        {
          AVPacket packet;
          while(Dequeue(packet)) {
              av_packet_unref(&packet);
          }
          First = Last = nullptr;
          Count = Size = 0;
        }

        /*!
         * @brief Enqueue a new packet
         * @param packet packet to enqueue
         */
        void Enqueue(const AVPacket* packet);

        /*!
         * @brief Dequeue a packet or return nullptr of the queue is empty.
         * This call is non blocking
         * @param packet packet to dequeue
         * @return True if the packet is valid
         */
        bool Dequeue(AVPacket& pkt);
    };

    /*!
     * @brief Internal context, all embedded in a POD object
     */
    class PlayerContext
    {
      public:
        //! Global audio/video context
        AVFormatContext* AudioVideoContext;

        //! Index of the first audio stream available in the file
        int AudioStreamIndex;
        //! Index of the first video stream available in the file
        int VideoStreamIndex;

        //! Audio codec
        AVCodec* AudioCodec;
        //! Video codec
        AVCodec* VideoCodec;
        //! Audio codec context
        AVCodecContext* AudioCodecContext;
        //! Video codec context
        AVCodecContext* VideoCodecContext;

        //! Rescaler context
        SwrContext* ResamplerContext;
        //! Color Space context
        SwsContext* ColorsSpaceContext;

        //! Audio packets
        AudioPacketQueue AudioQueue;

        //! Frame buffer
        unsigned char* FrameBuffer;

        //! Source video Frame in native pixel format
        AVFrame* Frame;
        //! Video Frame transcode to RGB
        AVFrame* FrameRGB[2];
        //! RGB frame access locker
        Mutex FrammeRGBLocker[2];
        //! Buffer in use by the decoder (0/1)
        unsigned int FrameInUse;

        //! Video width in pixel
        int Width;
        //!Video height in pixel
        int Height;

        //! Frame time in Nano-seconds
        long long FrameTime;
        //! Video duration in milliseconds
        int TotalTime;

        PlayerContext()
          : AudioVideoContext(nullptr),
            AudioStreamIndex(-1),
            VideoStreamIndex(-1),
            AudioCodec(nullptr),
            VideoCodec(nullptr),
            AudioCodecContext(nullptr),
            VideoCodecContext(nullptr),
            ResamplerContext(nullptr),
            ColorsSpaceContext(nullptr),
            FrameBuffer(nullptr),
            Frame(nullptr),
            FrameRGB(),
            FrameInUse(0),
            Width(0),
            Height(0),
            FrameTime(0),
            TotalTime(0)
        {
        }

        void Dispose()
        {
          // Protect both access to RGB data
          FrammeRGBLocker[0].Lock();
          FrammeRGBLocker[1].Lock();

          if (AudioVideoContext != nullptr ) avformat_close_input(&AudioVideoContext);
          if (AudioCodecContext != nullptr ) avcodec_free_context(&AudioCodecContext);
          if (VideoCodecContext != nullptr ) avcodec_free_context(&VideoCodecContext);
          if (ResamplerContext != nullptr  ) swr_free(&ResamplerContext);
          if (ColorsSpaceContext != nullptr) sws_freeContext(ColorsSpaceContext);
          if (Frame != nullptr             ) av_frame_free(&Frame);
          if (FrameRGB[0] != nullptr       ) av_frame_free(&FrameRGB[0]);
          if (FrameRGB[1] != nullptr       ) av_frame_free(&FrameRGB[1]);
          if (FrameBuffer != nullptr       ) av_free(FrameBuffer);

          AudioVideoContext = nullptr;
          AudioCodec = VideoCodec = nullptr;
          AudioCodecContext = VideoCodecContext = nullptr;
          ResamplerContext = nullptr;
          ColorsSpaceContext = nullptr;
          AudioStreamIndex = VideoStreamIndex = -1;
          FrameBuffer = nullptr;
          Frame = FrameRGB[0] = FrameRGB[1] = nullptr;
          Width = Height = 0;
          FrameInUse = 0;
          FrameTime = 0;

          AudioQueue.Reset();

          // Unlock RGB data
          FrammeRGBLocker[0].UnLock();
          FrammeRGBLocker[1].UnLock();
        }

        [[nodiscard]] bool IsInitialied() const { return AudioVideoContext != nullptr; }
    };

    static constexpr int SDL_AUDIO_BUFFER_SIZE = 4096;

    //! Signal used to unlock the thread and actually run the video decoding
    Signal mSignal;
    //! Signal used to instruct other thread a video has been stopped
    Signal mUnfreezeSignal;

    //! Path protector
    Mutex mGuardian;
    //! Video filename
    Path mFileName;
    //! Video changed flag
    volatile bool mVideoChanged;
    //! Video is playing
    volatile bool mVideoIsPlaying;

    //! Global context
    PlayerContext mContext;
    //! Textures to render
    TextureData mTexture;
    //! Texture protector
    Mutex mTextureSyncer;

    //! Last heartbeat timer
    HighResolutionTimer mHeartbeat;

    //! Audio buffer
    static unsigned char mConvertedData[(192000 * 3) / 2];
    //! Audio buffer pointer
    static unsigned char* mConvertedDataPointer;

    /*!
     * Thread main loop
     */
    void Run() override;

    /*!
     * @brief Unlock the thread on exit
     */
    void Break() override
    {
      mSignal.Fire();
    }

    static void AudioCallback(void *userdata, unsigned char* stream, int len)
    {
      ((NewVideoEngine*)userdata)->DecodeAudioFrameOnDemand(stream, len);
    }

    bool InitializeDecoder();

    void DecodeAudioFrameOnDemand(unsigned char * stream, int len);

    int DecodeAudioFrame(AVCodecContext& audioContext, unsigned char* buffer, int size);

    void DecodeFrames(bool decodeAudio = false);

    void FinalizeDecoder();

    /*!
     * @brief Start the video engine. After calling this method, the player is ready to play video
     */
    void StartEngine() { Thread::Start("VideoEngine"); }

    //! Empty audio buffers to avoid start noise
    static void ClearAudioBuffers();

    /*!
     * @brief Sleep the requested nanoseconds
     * @param nanoseconds Nanoseconds to sleep
     * @return Nanosecond remaining if the sleep exited before the given time
     */
    static int NanoSleep(long long nanoseconds);

    //! Convert fourCC code to char* string
    static char* FourCCToString(unsigned int fourcc);
};

#pragma GCC diagnostic pop
