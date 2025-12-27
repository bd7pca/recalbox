//
// Created by digi on 12/22/25.
//

#include "CardReaderConsoleView.h"
#include "ViewController.h"
#include "VideoEngine.h"


CardReaderConsoleView::CardReaderConsoleView(WindowManager& window)
  : Gui(window), mVideo(window, nullptr, VideoComponent::AllowedEffects::None), started(false)
{
  mPosition.Set(0,0,0);
  mIsProcessing = true;
}

void CardReaderConsoleView::Render(const Transform4x4f& parentTrans)
{
  Transform4x4f trans = (parentTrans * getTransform()).round();
  Renderer::SetMatrix(trans);
  Renderer::DrawRectangle(.0, .0, mSize.x(), mSize.y(), Colors::Common::Blue);
  if (!started)
    Reset();
  mVideo.Render(parentTrans);
}

bool CardReaderConsoleView::ProcessInput(const InputCompactEvent& event)
{
  if(RecalboxConf::Instance().GetCRConsoleModeExit() == "hkstart" && event.HotkeyStartReleased())
  {
    // That is disguisting
    ViewController::Instance().goToLoadingAndFirstSystemOrGameView();
    return true;
  }
  else if (event.StartPressed())
    mStartPressed = DateTime();
  else if (RecalboxConf::Instance().GetCRConsoleModeExit() == "start5sec" &&
    event.StartReleased() && DateTime().ToEpochTime() - mStartPressed .ToEpochTime() > 4)
  {
      ViewController::Instance().goToLoadingAndFirstSystemOrGameView();
      return true;
  }
  return false;
}

void CardReaderConsoleView::Reset()
{
  mVideo.setOrigin(0.5, 0.5);
  mVideo.setPosition(0.5 * Renderer::Instance().DisplayWidthAsFloat(), 0.5 * Renderer::Instance().DisplayHeightAsFloat());
  mVideo.setKeepRatio(true);
  mVideo.setResize(Renderer::Instance().DisplayWidthAsFloat()*2, Renderer::Instance().DisplayHeightAsFloat());
  String path = "/recalbox/system/resources/cardreader/";
  path.Append(RecalboxConf::Instance().GetCRConsoleModeVideo()).Append(".mp4");
  mVideo.setVideo(Path(path), 0, 0, true);
  mVideo.OnPathChanged();
  started = true;
}

