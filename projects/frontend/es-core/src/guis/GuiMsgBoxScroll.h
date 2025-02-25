#pragma once

#include <guis/Gui.h>
#include <components/NinePatchComponent.h>
#include <components/ComponentGrid.h>
#include <components/VerticalScrollableContainer.h>
#include "components/MarkdownText.h"

class TextComponent;
class ButtonComponent;
class ScrollableContainer;

class GuiMsgBoxScroll : public Gui
{
  public:
    GuiMsgBoxScroll(WindowManager& window, const String& title, const String& text,
                    const String& name1, const std::function<void()>& func1,
                    const String& name2, const std::function<void()>& func2,
                    const String& name3, const std::function<void()>& func3,
                    TextAlignment align, float size);
    GuiMsgBoxScroll(WindowManager& window, const String& title, const String& text,
                    const String& name1, const std::function<void()>& func1,
                    const String& name2, const std::function<void()>& func2,
                    const String& name3, const std::function<void()>& func3,
                    TextAlignment align)
      : GuiMsgBoxScroll(window, title, text, name1, func1, name2, func2, name3, func3, align, 0)
    {
    }
    GuiMsgBoxScroll(WindowManager& window, const String& title, const String& text,
                    const String& name1, const std::function<void()>& func1,
                    const String& name2, const std::function<void()>& func2,
                    const String& name3, const std::function<void()>& func3)
      : GuiMsgBoxScroll(window, title, text, name1, func1, name2, func2, name3, func3, TextAlignment::Center, 0.0f)
    {
    }
    GuiMsgBoxScroll(WindowManager& window, const String& title, const String& text,
                    const String& name1, const std::function<void()>& func1,
                    const String& name2, const std::function<void()>& func2)
      : GuiMsgBoxScroll(window, title, text, name1, func1, name2, func2, String::Empty, nullptr, TextAlignment::Center, 0.0f)
    {
    }
    GuiMsgBoxScroll(WindowManager& window, const String& title, const String& text,
                    const String& name1, const std::function<void()>& func1)
      : GuiMsgBoxScroll(window, title, text, name1, func1, String::Empty, nullptr, String::Empty, nullptr, TextAlignment::Center, 0.0f)
    {
    }

  void Update(int deltaTime);
	bool ProcessInput(const InputCompactEvent& event) override;
	void onSizeChanged() override;
  bool CollectHelpItems(Help& help)  override { return mGrid.CollectHelpItems(help); }

  GuiMsgBoxScroll* SetDefaultButton(int index);

  private:
	void deleteMeAndCall(const std::function<void()>& func);

	NinePatchComponent mBackground;
	ComponentGrid mGrid;

	std::shared_ptr<TextComponent> mTitle;
	std::shared_ptr<MarkdownText> mMsg;
	std::vector< std::shared_ptr<ButtonComponent> > mButtons;
	std::shared_ptr<ComponentGrid> mButtonGrid;
	std::function<void()> mAcceleratorFunc;

  int mSpace;

  enum class ScrollSteps
  {
    LeftPause,     //!< Start with a smart pause
    ScrollToRight, //!< Scroll until th elast char is visible
    RightPause,    //!< Smart pause again to let the user read the end
    RollOver,      //!< Scroll until text #2 left part is on the start position and then restart
  };

  static constexpr int sScrollSpeed1 = 40; // In pixel per seconds
  static constexpr int sScrollSpeed2 = 80; // In pixel per seconds
  static constexpr int sScrollPause = 5000; // In milliseconds

  int mScrollOffset;
  int mScrollTime;
  int mLastDirection;
  ScrollSteps mScrollStep;
  bool mAutoScroll;
};
