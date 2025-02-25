//
// Created by bkg2k on 04/12/23.
//

#include "TextScrollComponent.h"

#include "Renderer.h"
#include "utils/Log.h"
#include "WindowManager.h"
#include "themes/ThemeData.h"
#include "utils/Files.h"
#include <rendering/fonts/FontManager.h>

TextScrollComponent::TextScrollComponent(WindowManager&window)
  : ThemableComponent(window)
  , mFont(&FontManager::Instance().FromDefault(FONT_SIZE_MEDIUM))
  , mStep(ScrollSteps::LeftPause)
  , mMarqueeTime(0)
  , mOffset(0)
  , mTextWidth(0)
  , mTextHeight(0)
  , mColor(0x000000FF)
  , mOriginColor(0x000000FF)
  , mBgColor(0)
  , mColorOpacity(0xFF)
  , mBgColorOpacity(0)
  , mAlignment(::Alignment::CenterLeft)
  , mRenderBackground(false)
  , mUppercase(false)
{
  mPosition = Vector3f::Zero();
  mSize = Vector2f::Zero();
}

TextScrollComponent::TextScrollComponent(WindowManager&window, const String& text, NewFont* font, unsigned int color)
  : TextScrollComponent(window)
{
  mFont = font;
  mText = text;
  mColor = color;
  mColorOpacity = (unsigned char)(color & 0xFF);
  mOriginColor = color;
  onTextChanged();
}

TextScrollComponent::TextScrollComponent(WindowManager&window, const String& text, NewFont* font, unsigned int color, ::Alignment align)
  : TextScrollComponent(window)
{
  mFont = font;
  mText = text;
  mColor = color;
  mColorOpacity = (unsigned char)(color & 0xFF);
  mOriginColor = color;
  mAlignment = align;
  onTextChanged();
}

TextScrollComponent::TextScrollComponent(WindowManager&window, const String& text, NewFont* font, unsigned int color, ::Alignment align,
                             Vector3f pos, Vector2f size, unsigned int bgcolor)
  : TextScrollComponent(window, text, font, color, align)
{
  mBgColor = bgcolor;
  mBgColorOpacity = (unsigned char)(bgcolor & 0xFF);
  mPosition = pos;
  mSize = size;
}

void TextScrollComponent::setFont(NewFont* font)
{
  mFont = font;
  onTextChanged();
}

void TextScrollComponent::setColor(unsigned int color)
{
  mColor = color;
  unsigned char opacity = mColor & 0x000000FF;
  Component::setOpacity(opacity);

  mColorOpacity = mColor & 0x000000FF;
}

//  Set the color of the background box
void TextScrollComponent::setBackgroundColor(unsigned int color)
{
  mBgColor = color;
  mBgColorOpacity = mBgColor & 0x000000FF;
}

//  Scale the opacity
void TextScrollComponent::setOpacity(unsigned char opacity)
{
  // This method is mostly called to do fading in-out of the Text component element.
  // Therefore, we assume here that opacity is a fractional value (expressed as an int 0-255),
  // of the opacity originally set with setColor() or setBackgroundColor().

  unsigned char o = (unsigned char)((float)opacity / 255.f * (float) mColorOpacity);
  mColor = (mColor & 0xFFFFFF00) | (unsigned char) o;

  unsigned char bgo = (unsigned char)((float)opacity / 255.f * (float)mBgColorOpacity);
  mBgColor = (mBgColor & 0xFFFFFF00) | (unsigned char)bgo;

  Component::setOpacity(opacity);
}

void TextScrollComponent::setText(const String& text)
{
  mText = text;
  onTextChanged();
}

void TextScrollComponent::setUppercase(bool uppercase)
{
  mUppercase = uppercase;
  onTextChanged();
}

void TextScrollComponent::Update(int deltaTime)
{
  mOffset = 0;
  if (mTextWidth > mSize.x())
  {
    int width = (int)mSize.x();
    if (mTextWidth > width)
    {
      switch (mStep)
      {
        case ScrollSteps::LeftPause:
        {
          mOffset = 0;
          if (mMarqueeTime > sScrollPause) { mMarqueeTime = 0; mStep = ScrollSteps::ScrollToRight; }
          break;
        }
        case ScrollSteps::ScrollToRight:
        {
          mOffset = (mMarqueeTime * sScrollSpeed1) / 1000;
          if (mOffset >= (int)(mTextWidth - width)) { mMarqueeTime = 0; mOffset = (int)(mTextWidth - width); mStep = ScrollSteps::RightPause;}
          break;
        }
        case ScrollSteps::RightPause:
        {
          mOffset = (int)(mTextWidth - width);
          if (mMarqueeTime > sScrollPause) { mMarqueeTime = 0; mStep = ScrollSteps::RollOver; }
          break;
        }
        case ScrollSteps::RollOver:
        {
          mOffset = (int)(mTextWidth - width) + (mMarqueeTime * sScrollSpeed2) / 1000;
          if (mOffset >= mTextWidth + (int)mSize.x() / 4) { mMarqueeTime = 0; mOffset = 0; mStep = ScrollSteps::LeftPause;}
          break;
        }
        default: break;
      }       
      mMarqueeTime += deltaTime;
    }
  }

  Component::Update(deltaTime);
}

void TextScrollComponent::Render(const Transform4x4f& parentTrans)
{
  if(mThemeDisabled) return;
  Transform4x4f trans = parentTrans * getTransform();
  Renderer::SetMatrix(trans);

  if (mRenderBackground)
    Renderer::DrawRectangle(0.f, 0.f, mSize.x(), mSize.y(), mBgColor);

  if (mText.empty()) return;

  float xOff = 0;
  float yOff = 0;
  switch(AlignmentExtractVertical(mAlignment))
  {
    case ::VerticalAlignment::Center: yOff = (getSize().y() - mFont->Height()) / 2.0f; break;
    case ::VerticalAlignment::Bottom: yOff = (getSize().y() - mFont->Height()); break;
    case ::VerticalAlignment::Top:
    default: break;
  }
  switch(AlignmentExtractHorizontal(mAlignment))
  {
    case HorizontalAlignment::Center: if (mTextWidth <= mSize.x()) xOff = (getSize().x() - mTextWidth) / 2.0f; break;
    case HorizontalAlignment::Right: xOff = (getSize().x() - mTextWidth); break;
    case HorizontalAlignment::Left:break;
    default: break;
  }
  Vector3f off(xOff + (float)((AlignmentExtractHorizontal(mAlignment) == HorizontalAlignment::Right) ? mOffset : - mOffset), yOff, 0);

  // Get clipping area
  Renderer::Instance().Clip(trans, mSize);

  // Render text
  trans.translate(off);
  trans.round();
  Renderer::SetMatrix(trans);
  mFont->DrawText(mText, 0, 0, mColor, ::Alignment::TopLeft);
  if (mOffset != 0)
  {
    float subOffset = mTextWidth + mSize.x() / 4;
    if (AlignmentExtractHorizontal(mAlignment) == ::HorizontalAlignment::Right) subOffset = -subOffset;
    trans.translate(subOffset, 0);
    trans.round();
    Renderer::SetMatrix(trans);
    mFont->DrawText(mText, 0, 0, mColor, ::Alignment::TopLeft);
  }

  Renderer::Instance().Unclip();
}

void TextScrollComponent::onTextChanged()
{
  mTextWidth = mFont->TextWidth(mUppercase ? mText.ToUpperCaseUTF8() : mText);
}

void TextScrollComponent::setAlignment(::Alignment align)
{
  mAlignment = align;
  onTextChanged();
}

void TextScrollComponent::OnApplyThemeElement(const ThemeElement& element, ThemePropertyCategory properties)
{
  if (hasFlag(properties, ThemePropertyCategory::Color))
  {
    setColor(element.HasProperty(ThemePropertyName::Color) ? (unsigned int)element.AsInt(ThemePropertyName::Color) : 0);
    bool hasProp = element.HasProperty(ThemePropertyName::BackgroundColor);
    setBackgroundColor(hasProp ? (unsigned int)element.AsInt(ThemePropertyName::BackgroundColor) : 0);
    setRenderBackground(hasProp);
  }

  if(hasFlag(properties, ThemePropertyCategory::Alignment))
  {
    if (element.HasProperty(ThemePropertyName::Alignment))
    {
      String str = element.AsString(ThemePropertyName::Alignment);
      if      (str == "left")         mAlignment = Alignment::CenterLeft;
      else if (str == "center")       mAlignment = Alignment::Center;
      else if (str == "right")        mAlignment = Alignment::CenterRight;
      else if (str == "top")          mAlignment = Alignment::Center;
      else if (str == "bottom")       mAlignment = Alignment::CenterRight;
      else if (str == "topleft")      mAlignment = Alignment::TopLeft;
      else if (str == "topcenter")    mAlignment = Alignment::TopCenter;
      else if (str == "topright")     mAlignment = Alignment::TopRight;
      else if (str == "centerleft")   mAlignment = Alignment::CenterLeft;
      else if (str == "centerright")  mAlignment = Alignment::CenterRight;
      else if (str == "bottomleft")   mAlignment = Alignment::BottomLeft;
      else if (str == "bottomcenter") mAlignment = Alignment::BottomCenter;
      else if (str == "bottomright")  mAlignment = Alignment::BottomRight;
      else { LOG(LogError) << "[TextComponent] Unknown text alignment string: " << str; }
    }
    else setAlignment(::Alignment::CenterLeft);
  }

  if (hasFlag(properties, ThemePropertyCategory::Text | ThemePropertyCategory::Path))
  {
    if      (element.HasProperty(ThemePropertyName::Text)) setText(element.AsString(ThemePropertyName::Text));
    else if (element.HasProperty(ThemePropertyName::Path)) setText(Files::LoadFile(element.AsPath(ThemePropertyName::Path)));
    else                                                   setText(String::Empty);
  }

  if (hasFlag(properties, ThemePropertyCategory::ForceUppercase))
    setUppercase(element.HasProperty(ThemePropertyName::ForceUppercase) && element.AsBool(ThemePropertyName::ForceUppercase));

  setFont(&FontManager::Instance().FromTheme(element, properties, mFont));
}
