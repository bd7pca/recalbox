//
// Created by Pit64 on 11/11/25
//
#pragma once

#include <usernotifications/ScriptOutputListenerInterface.h>
#include <utils/os/fs/Path.h>
#include <utils/sync/SyncMessageSender.h>
#include <utils/os/system/Thread.h>
#include <WindowManager.h>

//! Forward declarations
class GuiASyncWaiter;

class MenuModalUserScript : private ScriptOutputListenerInterface
                          , private Thread
                          , private ISyncMessageReceiver<void>
{
  public:
    /*!
     * @brief Factory method to create and start a user script execution
     * @param window Window manager reference for displaying UI elements
     * @param scriptIndex Index of the script to run
     */
    static void CreateUserScriptRunner(WindowManager& window, int scriptIndex)
    {
      // Create new instance
      MenuModalUserScript* runner = new MenuModalUserScript(window, scriptIndex);
      runner->Start();
    }

    /*!
     * @brief Destructor - closes any open progress dialog and stops thread
     */
    ~MenuModalUserScript() override;

    /*!
     * @brief Start the script execution in a separate thread
     */
    void Start();

  private:
    //! Script events
    enum class ScriptEvent
    {
      Start, //!< Script just started
      Line,  //!< Script just emitted a line to stdout
      Stop,  //!< Script stopped
    };

    //! Pending event data
    struct EventData
    {
      ScriptEvent mType;
      Path mPath;
      ScriptAttributes mAttributes;
      String mLastLine;
      String mStdOut;
      String mStdErr;
      bool mError;

      // Start constructor
      EventData(const Path& path, ScriptAttributes attributes)
        : mType(ScriptEvent::Start), mPath(path), mAttributes(attributes), mError(false) {}

      // Line constructor
      EventData(const Path& path, ScriptAttributes attributes, const String& line)
        : mType(ScriptEvent::Line), mPath(path), mAttributes(attributes), mLastLine(line), mError(false) {}

      // Stop constructor
      EventData(const Path& path, ScriptAttributes attributes, const String& output, bool error, const String& errors)
        : mType(ScriptEvent::Stop), mPath(path), mAttributes(attributes), mStdOut(output), mStdErr(errors), mError(error) {}
    };

    //! Constructor
    explicit MenuModalUserScript(WindowManager& window, int scriptIndex);

    WindowManager& mWindow;
    SyncMessageSender<void> mSender;
    GuiASyncWaiter* mWaiter;
    int mScriptIndex;

    //! Pending packets
    std::vector<EventData> mPendingData;
    //! Pending data guardian
    Mutex mGuardian;

    /*!
     * @brief Extract and format the script name with icons
     * @param script Script path
     * @param attributes Script attributes
     * @return Formatted script name with icons
     */
    static String ExtractScriptName(const Path& script, ScriptAttributes attributes);

    /*
     * ScriptOutputListenerInterface implementation (called from script thread)
     */
    void ScriptStarts(const Path& script, ScriptAttributes attributes) override;
    void ScriptOutputLine(const Path& script, ScriptAttributes attributes, const String& line) override;
    void ScriptCompleted(const Path& script, ScriptAttributes attributes, const String& output, bool error, const String& errors) override;

    /*
     * Thread implementation
     */
    void Run() override;

    /*
     * ISyncMessageReceiver implementation (called from main thread)
     */
    void ReceiveSyncMessage() override;
};