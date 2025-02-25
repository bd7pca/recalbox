#include <guis/GuiMsgBoxScroll.h>
#include <components/TextComponent.h>
#include <components/ButtonComponent.h>
#include <components/MenuComponent.h> // for makeButtonGrid

//#define HORIZONTAL_PADDING_PX 20

GuiMsgBoxScroll::GuiMsgBoxScroll(WindowManager& window,
                                 const String& title, const String& text,
                                 const String& name1, const std::function<void()>& func1,
                                 const String& name2, const std::function<void()>& func2,
                                 const String& name3, const std::function<void()>& func3,
                                 ::Alignment align, float height)
  : Gui(window)
  , mBackground(window, Path(":/frame.png"))
  , mGrid(window, Vector2i(3, 3))
  , mSpace(Renderer::Instance().DisplayHeightAsInt() / 40)
  , mScrollOffset(0)
  , mScrollTime(0)
  , mLastDirection(0)
  , mScrollStep(ScrollSteps::LeftPause)
  , mAutoScroll(true)
{
  if (mSpace > 20) mSpace = 20;
  if (mSpace < 6) mSpace = 6;
	(void)height;

	float width = Renderer::Instance().DisplayWidthAsFloat() * 0.8f; // max width
	float minWidth = Renderer::Instance().DisplayWidthAsFloat() * 0.4f; // minimum width

  const MenuThemeData& menuTheme = ThemeManager::Instance().Menu();

	mBackground.setImagePath(menuTheme.Background().path);
	mBackground.setCenterColor(menuTheme.Background().color);
	mBackground.setEdgeColor(menuTheme.Background().color);

	mTitle = std::make_shared<TextComponent>(mWindow, title, menuTheme.Title().font, menuTheme.Title().color, ::Alignment::Center);

  //new MarkdownText(mWindow, text, menuTheme.SmallText().color, Alignment::TopLeft);
	mMsg = std::make_shared<MarkdownText>(mWindow, text, menuTheme.SmallText().color, AlignmentReplaceVertical(align, VerticalAlignment::Top));
  // Make text cutting at maximum width so that we can check if there is enough room
  mMsg->setSize(width - 2 * mSpace, 0);

	// create the buttons
	mButtons.push_back(std::make_shared<ButtonComponent>(mWindow, name1, name1, std::bind(&GuiMsgBoxScroll::deleteMeAndCall, this, func1)));
	if(!name2.empty()) mButtons.push_back(std::make_shared<ButtonComponent>(mWindow, name2, name3, std::bind(&GuiMsgBoxScroll::deleteMeAndCall, this, func2)));
	if(!name3.empty()) mButtons.push_back(std::make_shared<ButtonComponent>(mWindow, name3, name3, std::bind(&GuiMsgBoxScroll::deleteMeAndCall, this, func3)));

	// put the buttons into a ComponentGrid
	mButtonGrid = MenuComponent::MakeButtonGrid(mWindow, mButtons);

  width = Math::max(mButtonGrid->getSize().x(), (float)mMsg->Width());
  width = Math::max(width, minWidth);

  const float msgHeight = Math::min(Renderer::Instance().DisplayHeightAsFloat() * 0.5f, (float)mMsg->Height());

  mGrid.setSize(width + (float)mSpace * 2, mButtonGrid->getSize().y() + msgHeight + mTitle->getSize().y());
  //mGrid.setSize(width, Renderer::Instance().DisplayHeightAsFloat() * 0.4f);
  mGrid.setRowHeightPerc(0, (float)mTitle->getFont()->Height() * 1.5f / mGrid.getSize().y());
  mGrid.setRowHeightPerc(2, mButtonGrid->getSize().y() * 1.2f / mGrid.getSize().y());
  mGrid.setColWidthPerc(0, (float)mSpace / mGrid.getSize().x());
  mGrid.setColWidthPerc(2, (float)mSpace / mGrid.getSize().x());
  mGrid.setEntry(mTitle, Vector2i(1, 0), false, true);
  mGrid.setEntry(mMsg, Vector2i(1, 1), false, true);
	mGrid.setEntry(mButtonGrid, Vector2i(1, 2), true, false, Vector2i(1, 1));

	// center for good measure
  setSize(mGrid.getSize());
	setPosition((Renderer::Instance().DisplayWidthAsFloat() - mSize.x()) / 2, (Renderer::Instance().DisplayHeightAsFloat() - mSize.y()) / 2);

	addChild(&mBackground);
	addChild(&mGrid);

  // set accelerator automatically (button to press when "b" is pressed)
  if(mButtons.size() == 1)
  {
    mAcceleratorFunc = mButtons.front()->getPressedFunc();
  }else
  {
    for (auto& mButton : mButtons)
      if (String buttonUC = mButton->getText().ToUpperCase(); buttonUC == "OK" || buttonUC == "NO") // #TODO Do not rely on button texts
      {
        mAcceleratorFunc = mButton->getPressedFunc();
        break;
      }
  }

}

bool GuiMsgBoxScroll::ProcessInput(const InputCompactEvent& event)
{
	// special case for when GuiMsgBox comes up to report errors before anything has been configured
	/* when it's not configured, allow to remove the message box too to allow the configdevice window a chance */
	if(mAcceleratorFunc && event.AskForConfiguration())
	{
		mAcceleratorFunc();
		return true;
	}

  if (event.J2DownPressed()) { mLastDirection = 1; mAutoScroll = false; return true; }
  if (event.J2UpPressed()) { mLastDirection = -1; mAutoScroll = false; return true; }
  if (event.J2DownReleased()) { mLastDirection = 0; return true; }
  if (event.J2UpReleased()) { mLastDirection = 0; return true; }

	return Component::ProcessInput(event);
}

void GuiMsgBoxScroll::onSizeChanged()
{
	//mGrid.setSize(mSize);
	//mGrid.setRowHeightPerc(0, (float)mTitle->getFont()->Height() * 1.5f / mSize.y());
	//mGrid.setRowHeightPerc(2, mButtonGrid->getSize().y() / mSize.y());
	//mGrid.onSizeChanged();

	mBackground.fitTo(mSize, Vector3f::Zero(), Vector2f(-32, -32));
}

void GuiMsgBoxScroll::deleteMeAndCall(const std::function<void()>& func)
{
	Close();
	if(func) func();
}

GuiMsgBoxScroll* GuiMsgBoxScroll::SetDefaultButton(int index)
{
  if ((unsigned int)index < (unsigned int)mButtons.size())
    mButtonGrid->setCursorTo(mButtons[index]);

  return this;
}

void GuiMsgBoxScroll::Update(int deltaTime)
{
  int height = (int)mSize.y();
  int textHeight = mMsg->Height();
  if (textHeight <= (int)mSize.y()) return;

  if (!mAutoScroll)
  {
    mScrollOffset += mLastDirection * (Renderer::Instance().DisplayHeightAsInt() / 200);
    if (mScrollOffset < 0) mScrollOffset = 0;
    if (mScrollOffset > textHeight) mScrollOffset = textHeight;
  }
  else
  {
    switch (mScrollStep)
    {
      case ScrollSteps::LeftPause:
      {
        mScrollOffset = 0;
        if (mScrollTime > sScrollPause) { mScrollTime = 0; mScrollStep = ScrollSteps::ScrollToRight; }
        break;
      }
      case ScrollSteps::ScrollToRight:
      {
        mScrollOffset = (mScrollTime * sScrollSpeed1) / 1000;
        if (mScrollOffset >= textHeight - height) { mScrollTime = 0; mScrollOffset = textHeight - height; mScrollStep = ScrollSteps::RightPause;}
        break;
      }
      case ScrollSteps::RightPause:
      {
        mScrollOffset = textHeight - height;
        if (mScrollTime > sScrollPause) { mScrollTime = 0; mScrollStep = ScrollSteps::RollOver; }
        break;
      }
      case ScrollSteps::RollOver:
      {
        mScrollOffset = textHeight - height + (mScrollTime * sScrollSpeed2) / 1000;
        if (mScrollOffset >= textHeight + height / 4) { mScrollTime = 0; mScrollOffset = 0; mScrollStep = ScrollSteps::LeftPause;}
        break;
      }
      default: break;
    }
    mScrollTime += deltaTime;
  }

  Component::Update(deltaTime);
}
