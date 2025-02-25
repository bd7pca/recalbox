//
// Created by bkg2k on 24/05/2021.
//
// As part of the RECALBOX Project
// http://www.recalbox.com
//

#include "MarkdownText.h"
#include <rendering/fonts/FontManager.h>
#include <utils/markdown/MarkdownParser.h>
#include "rendering/opengl/Primitives.h"
#include "utils/Files.h"
#include <Renderer.h>

String MarkdownText::sBullet("  \u26ab ");

MarkdownText& MarkdownText::SetText(const String& text)
{
  if (mText != text)
  {
    mText = text;
    RebuildRequired();
  }
  return *this;
}

void MarkdownText::Render(const Transform4x4f& parentTrans)
{
  Transform4x4f trans = parentTrans * getTransform();
  Renderer::SetMatrix(trans);
  
  if (mFontHolder.IsValid()) // Do nothing until fonts are initialized
  {
    Rectangle inner = Rectangle(0, 0, mSize.x(), mSize.y()).Contract(mPadding, mPadding);
    Renderer::Instance().Clip(inner);

    if ((mBackgroundColor & 0xFF) != 0)
    {
      Renderer::SetMatrix(trans);
      Renderer::DrawRectangle(inner, mBackgroundColor);
    }
    
    // Vertical offset
    int offset = 0;
    switch(AlignmentExtractVertical(mAlignment))
    {
      case VerticalAlignment::Center: offset = ((int)mSize.y() - mTextHeight) / 2; break;
      case VerticalAlignment::Bottom: offset = (int)mSize.y() - mTextHeight; break;
      case VerticalAlignment::Top:
      default: break;
    }

    FontEffect effect;
    Colors::ColorARGB color = mColor;
    for(int i = 0; i < mChunks.Count(); ++i)
    {
      const Chunk& chunk = mChunks(i);
      effect.Reset();
      effect.SetBold(hasFlag(chunk.Draw, DrawingProperties::FontBold));
      effect.SetItalic(hasFlag(chunk.Draw, DrawingProperties::FontItalic));

      // Text
      if ((float)(chunk.YOffset + offset) <= inner.Bottom() && (float)(chunk.YOffset + offset + chunk.Font->Height()) >= inner.Top())
      {
        if (hasFlag(chunk.Draw, DrawingProperties::Bullet))
          chunk.Font->DrawText(sBullet, inner, (float) chunk.XOffset, (float) (chunk.YOffset + offset), color, Alignment::TopLeft, effect);
        else
          chunk.Font->DrawText(mText, chunk.OffsetInText, chunk.Length, inner, (float) chunk.XOffset, (float) (chunk.YOffset + offset), color, Alignment::TopLeft, effect);

        // Stroke?
        if (hasFlag(chunk.Draw, DrawingProperties::FontStrikeThru))
        {
          float Y = inner.Top() + (float)(chunk.YOffset + (chunk.Font->Height() >> 1)) + (float)offset;
          Primitives::DrawRectangle(inner.Left() + (float)chunk.XOffset, Y, (float)chunk.Width, 1.f, color);
        }
      }

      // Separator?
      if (hasFlag(chunk.Draw, DrawingProperties::Separator))
      {
        float Y = inner.Top() + (float)(chunk.YOffset + chunk.Font->Height() + (mFontHolder.Default().Height() >> 1)) + (float)offset;
        if (Y <= inner.Bottom() && Y >= inner.Top())
          Primitives::DrawRectangle(inner.Left(), Y, inner.Width(), 1.f, color);
      }
    }

    Renderer::Instance().Unclip();
  }
}

void MarkdownText::RebuildRequired()
{
  MarkdownParser parser;
  parser.Parse(mText);

  mChunks.Clear();
  mTextWidth = 0;
  const int paddedWidth = (int)(mSize.x() - 2.f * mPadding);
  int YOffset = 0;
  int XOffset = 0;
  int bulletOffset = 0;
  int fontHeight = 0;
  FontEffect effect;
  for(int i = 0; i < parser.ItemCount(); ++i)
  {
    // Get item
    const MarkdownItem& item = parser.Item(i);
    // Prepare effect
    effect.Reset();
    effect.SetBold(item.IsBold());
    effect.SetItalic(item.IsItalic());
    // Get font
    NewFont& font = mFontHolder.GetFrom(item);
    fontHeight = (int)((float)font.Height() * (mInterlineRatio + 1.f));
    // Bullets?
    if (item.HasBullet() || item.HasNumbered())
    {
      bulletOffset = font.TextWidth(sBullet);
      mChunks.Add({ &font, XOffset, YOffset, bulletOffset, 0, 0, 0, DrawingProperties::Bullet } );
      XOffset += bulletOffset;
      if (XOffset >= mTextWidth) mTextWidth = XOffset;
    }
    // Check room
    int dummy = item.TextStartIndex();
    String::Unicode unicode = mText.ReadUTF8(dummy);
    int firstCharWidth = font.TextWidth(String(unicode), effect);
    if (firstCharWidth >= paddedWidth - XOffset) { XOffset = bulletOffset; YOffset += fontHeight; }
    // Split
    NewFont::TextChunkList list = font.SplitText(mText.data(),
                                                 item.TextStartIndex(),
                                                 item.TextEndIndex() - item.TextStartIndex() + 1,
                                                 XOffset,
                                                 paddedWidth,
                                                 effect);
    // Check if the first chunk is out of bound. If so, insert a new line & repeat the split
    if (list.Chunks[0].Width + XOffset > paddedWidth)
    {
      XOffset = bulletOffset;
      YOffset += fontHeight;
      list = font.SplitText(mText.data(),
                            item.TextStartIndex(),
                           item.TextEndIndex() - item.TextStartIndex() + 1,
                           0,
                            paddedWidth,
                            effect);
    }
    // Record chunks
    bool split = list.Chunks.Count() > 1;
    int lastChunk = list.Chunks.Count() - 1;
    for(int c = 0; c < list.Chunks.Count(); ++c)
    {
      const NewFont::TextChunk& chunk = list.Chunks[c];
      // Add drawing chunk
      DrawingProperties properties = (item.IsBold() ? DrawingProperties::FontBold : DrawingProperties::None) |
                                     (item.IsItalic() ? DrawingProperties::FontItalic : DrawingProperties::None) |
                                     (item.IsStrikeTrhu() ? DrawingProperties::FontStrikeThru : DrawingProperties::None) |
                                     (item.HasHorizontalRule() ? DrawingProperties::Separator : DrawingProperties::None);
      mChunks.Add({ &font, XOffset, YOffset, chunk.Width, chunk.Start, chunk.Length, (unsigned char)item.Number(), properties } );
      // Advance of next chunk
      XOffset += chunk.Width;
      if (XOffset >= mTextWidth) mTextWidth = XOffset;
      if (split && c != lastChunk)  { XOffset = bulletOffset; YOffset += fontHeight; }
    }

    // New line?
    if (item.HasNewLine()) { XOffset = bulletOffset = 0; YOffset += fontHeight; }
    // Empty line?
    if (item.HasEmptyLine()) YOffset += mFontHolder.Default().Height();
    // Separator?
    if (item.HasHorizontalRule()) YOffset += mFontHolder.Default().Height();
  }

  if (AlignmentExtractHorizontal(mAlignment) != HorizontalAlignment::Left)
    RealignChunks();

  // Get total text height
  mTextHeight = YOffset + fontHeight;
}

void MarkdownText::RealignChunks()
{
  for(int start = 0; start < mChunks.Count(); )
  {
    // Find last chunk on the same line
    int y = mChunks[start].YOffset;
    int end = start + 1;
    while(end < mChunks.Count() && mChunks[end].YOffset == y) ++end;

    // Get line width
    int width = 0;
    for(int i = end; --i >= start; ) width += mChunks[i].Width;

    // Get offset
    int offset = 0;
    switch(AlignmentExtractHorizontal(mAlignment))
    {
      case HorizontalAlignment::Center: offset = ((int)mSize.x() - width) / 2; break;
      case HorizontalAlignment::Right: offset = (int)mSize.y() - width; break;
      case HorizontalAlignment::Left:
      default: break;
    }

    // Realign
    for(int i = end; --i >= start; ) mChunks(i).XOffset += offset;

    // Next line
    start = end;
  }
}

void MarkdownText::OnApplyThemeElement(const ThemeElement& element, ThemePropertyCategory properties)
{
  if (hasFlag(properties, ThemePropertyCategory::Color))
  {
    setColor(element.HasProperty(ThemePropertyName::Color) ? (unsigned int)element.AsInt(ThemePropertyName::Color) : 0);
    mBackgroundColor = element.HasProperty(ThemePropertyName::BackgroundColor) ? (unsigned int)element.AsInt(ThemePropertyName::BackgroundColor) : 0;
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
    else mAlignment = Alignment::TopLeft;
  }

  if (hasFlag(properties, ThemePropertyCategory::Text | ThemePropertyCategory::Path))
  {
    if      (element.HasProperty(ThemePropertyName::Text)) SetText(element.AsString(ThemePropertyName::Text));
    else if (element.HasProperty(ThemePropertyName::Path)) SetText(Files::LoadFile(element.AsPath(ThemePropertyName::Path)));
    else                                                   SetText(String::Empty);
  }

  if (hasFlag(properties, ThemePropertyCategory::LineSpacing))
    mInterlineRatio = element.HasProperty(ThemePropertyName::LineSpacing) ? element.AsFloat(ThemePropertyName::LineSpacing) : 1.5f;

  GetAllFontsFrom(element.HasProperty(ThemePropertyName::FontPath)  ? element.AsPath(ThemePropertyName::FontPath) : Path::Empty, Path::Empty); // No fixed font in theme for now
}

void MarkdownText::GetAllFontsFrom(const Path& baseFontFile, const Path& fixedFontFile)
{
  mFontHolder = MarkdownFontHolder(FontManager::Instance().FromTemplate(baseFontFile, FontTemplate::Tiny),
                                   FontManager::Instance().FromTemplate(baseFontFile, FontTemplate::Huge),
                                   FontManager::Instance().FromTemplate(baseFontFile, FontTemplate::Large),
                                   FontManager::Instance().FromTemplate(baseFontFile, FontTemplate::Medium),
                                   FontManager::Instance().FromTemplate(baseFontFile, FontTemplate::Small),
                                   FontManager::Instance().FromTemplate(fixedFontFile, FontTemplate::SmallFixed));
}

void MarkdownText::onSizeChanged()
{
  if (mSize.y() == 0)
  {
    RebuildRequired();
    mSize.y() = mTextHeight;
  }
}
