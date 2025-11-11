//
// Created by Pit64 on 11/11/25
//

#include "MenuModalUserScript.h"
#include <guis/GuiASyncWaiter.h>
#include <guis/GuiMsgBoxScroll.h>
#include <utils/locale/LocaleHelper.h>
#include <usernotifications/NotificationManager.h>

MenuModalUserScript::MenuModalUserScript(WindowManager& window, int scriptIndex)
  : mWindow(window)
  , mSender(*this)
  , mWaiter(nullptr)
  , mScriptIndex(scriptIndex)
{
}

MenuModalUserScript::~MenuModalUserScript()
{
  Thread::Stop();
  if (mWaiter != nullptr) mWaiter->Close();
}

void MenuModalUserScript::Start()
{
  Thread::Start("UserScript");
}

String MenuModalUserScript::ExtractScriptName(const Path& script, ScriptAttributes attributes)
{
  String name = script.FilenameWithoutDecorations();
  if ((attributes & (ScriptAttributes::Synced | ScriptAttributes::ReportProgress)) != 0) name.Append(' ');
  if (hasFlag(attributes, ScriptAttributes::Synced)) name.AppendUTF8(0xF1AF);
  if (hasFlag(attributes, ScriptAttributes::ReportProgress)) name.AppendUTF8(0xF1AE);
  return name;
}

void MenuModalUserScript::ScriptStarts(const Path& script, ScriptAttributes attributes)
{
  Mutex::AutoLock locker(mGuardian);
  mPendingData.push_back(EventData(script, attributes));
  mSender.Send();
}

void MenuModalUserScript::ScriptOutputLine(const Path& script, ScriptAttributes attributes, const String& line)
{
  Mutex::AutoLock locker(mGuardian);
  mPendingData.push_back(EventData(script, attributes, line));
  mSender.Send();
}

void MenuModalUserScript::ScriptCompleted(const Path& script, ScriptAttributes attributes, const String& output, bool error, const String& errors)
{
  Mutex::AutoLock locker(mGuardian);
  mPendingData.push_back(EventData(script, attributes, output, error, errors));
  mSender.Send();
}

void MenuModalUserScript::Run()
{
  NotificationManager::Instance().RunManualScriptAt(mScriptIndex, this);
}

void MenuModalUserScript::ReceiveSyncMessage()
{
  for(;;)
  {
    mGuardian.Lock();
    if (mPendingData.empty()) { mGuardian.UnLock(); break; }
    EventData data = mPendingData.front();
    mPendingData.erase(mPendingData.begin());
    mGuardian.UnLock();

    switch (data.mType)
    {
      case ScriptEvent::Start:
      {
        if ((data.mAttributes & ScriptAttributes::Synced) == 0)
          mWindow.displayMessage((_F(_("Script {0} started successfully!")) / ExtractScriptName(data.mPath, data.mAttributes)).ToString());
        else
        {
          mWaiter = new GuiASyncWaiter(mWindow, (_F(_("Running {0}...")) / ExtractScriptName(data.mPath, data.mAttributes)).ToString());
          mWindow.pushGui(mWaiter);
          // Force progress bar to show even if script only outputs text
          if (hasFlag(data.mAttributes, ScriptAttributes::ReportProgress))
            mWaiter->SetProgress(0);
        }
        break;
      }
      case ScriptEvent::Line:
      {
        if (mWaiter != nullptr)
        {
          int percent = 0;
          if (data.mLastLine.StartsWith('%') && data.mLastLine.TryAsInt(1, 0, percent))
            mWaiter->SetProgress(percent);
          else
            mWaiter->SetProgressText(data.mLastLine);
        }
        break;
      }
      case ScriptEvent::Stop:
      {
        if (mWaiter != nullptr)
          mWaiter->Close();

        if (hasFlag(data.mAttributes, ScriptAttributes::Synced))
        {
          String title = _("Script execution complete");
          if (data.mError)
          {
            String text = (_F(_("Script {0} has failed!")) / ExtractScriptName(data.mPath, data.mAttributes)).ToString();
            if (!data.mStdErr.empty())
              text.Append('\n').Append(_("With the following Error output:")).Append('\n').Append('\n').Append(data.mStdErr);
            mWindow.displayScrollMessage(title, text);
          }
          else
          {
            String text = (_F(_("Script {0} executed successfully!")) / ExtractScriptName(data.mPath, data.mAttributes)).ToString();
            if (!hasFlag(data.mAttributes, ScriptAttributes::ReportProgress) && !data.mStdOut.empty())
              text.Append('\n').Append(_("With the following output:")).Append('\n').Append('\n').Append(data.mStdOut);
            mWindow.displayScrollMessage(title, text);
          }
        }

        // Auto-delete after completion
        delete this;
        break;
      }
    }
  }
}