//
// Created by bkg2k on 26/03/2022.
//
// As part of the RECALBOX Project
// http://www.recalbox.com
//

#include "GuiInfoPopupSeamlessScraper.h"
#include "scraping/ScrapeResult.h"
#include <themes/MenuThemeData.h>
#include <components/TextComponent.h>
#include <components/ProgressBarComponent.h>
#include <systems/SystemData.h>
#include <themes/ThemeManager.h>
#include <scraping/ScraperSeamless.h>

String GuiInfoPopupSeamlessScraper::mTextTemplate("Scraping game %VALUE%/%TOTAL%\n%SYSTEM%\n%NAME%");

GuiInfoPopupSeamlessScraper::GuiInfoPopupSeamlessScraper(WindowManager& window)
  : StaticLifeCycleControler("SeamlessUI")
  , GuiInfoPopupBase(window, true, -1, PopupType::Scraper, 3, 2, Renderer::Instance().Is480pOrLower() ? 1.f : 1.6f)
  , mCounter(0)
  , mTotal(0)
{
}

float GuiInfoPopupSeamlessScraper::AddComponents(WindowManager& window, ComponentGrid& grid, float maxWidth, float maxHeight,
                                                 int paddingX, int paddingY)
{
  (void)paddingY;
  String iconText = "\uF1e4";

  const MenuThemeData& menuTheme = ThemeManager::Instance().Menu();
  float hwSize = Math::min(Renderer::Instance().DisplayHeightAsFloat(), Renderer::Instance().DisplayWidthAsFloat());
  unsigned int FONT_SIZE_ICON = (unsigned int)(0.04f * hwSize);
  unsigned int FONT_SIZE_TEXT = (unsigned int)(0.02f * hwSize);

  if(Renderer::Instance().Is480pOrLower())
  {
    FONT_SIZE_ICON = menuTheme.Text().font->getSize();
    FONT_SIZE_TEXT = menuTheme.Text().font->getSize();
  }

  mText        = std::make_shared<TextComponent>(window, "Starting background scraper...", Font::get((int)FONT_SIZE_TEXT), menuTheme.Text().color, TextAlignment::Top);
  mIcon        = std::make_shared<TextComponent>(window, iconText, Font::get((int)FONT_SIZE_ICON), menuTheme.Text().color, TextAlignment::Left);
  mProgressBar = std::make_shared<ProgressBarComponent>(window, 1);
  mImage       = std::make_shared<ImageComponent>(window);
  mNoImage     = std::make_shared<ImageComponent>(window);

  grid.setEntry(mIcon       , Vector2i(0, 0), false, false);
  grid.setEntry(mText       , Vector2i(1, 0), false, false);
  grid.setEntry(mImage      , Vector2i(2, 0), false, false);
  grid.setEntry(mNoImage    , Vector2i(2, 0), false, false);
  grid.setEntry(mProgressBar, Vector2i(0, 1), false, false, Vector2i(3, 1));

  mText->setSize(maxWidth - mIcon->getSize().y(), 0);
  float msgHeight = Math::min(maxHeight, Math::max(mText->getSize().y(), mIcon->getSize().y()));
  grid.setColWidthPerc(0, (float)(mIcon->getFont()->getSize() + paddingX) / maxWidth);
  grid.setColWidthPerc(2, (msgHeight * 1.5f) / maxWidth);
  grid.setRowHeightPerc(1, 0.16f);
  mProgressBar->setSize(maxWidth, 0);
  mImage->setResize(0.f, msgHeight * 0.9f);
  mNoImage->setResize(0.f, msgHeight * 0.9f);
  mNoImage->setImage(Path(":/no_image.png"));

  mText->setText("Scraper starting...");

  return msgHeight * 1.16f;
}

void GuiInfoPopupSeamlessScraper::SetScrapeResult(const FileData& game, int value, int total)
{
  if (Initialized())
  {
    mProgressBar->setMaxValue(total);
    mProgressBar->setCurrentValue(value);
    String msg(mTextTemplate);
    msg.Replace("%VALUE%", String(value))
       .Replace("%TOTAL%", String(total))
       .Replace("%NAME%", game.Metadata().Name())
       .Replace("%SYSTEM%", game.System().FullName());
    mText->setVerticalAlignment(TextAlignment::Top);
    mText->setSize(Grid().getColWidth(1), Grid().getRowHeight(0));
    mText->setText(msg);
    mProgressBar->setSize(mProgressBar->getSize().x(), Grid().getSize().y() * 0.08f);
    mImage->setResize(0.f, Grid().getRowHeight(0)* 0.9f);
    mNoImage->setResize(0.f, Grid().getRowHeight(0)* 0.9f);
    const MetadataDescriptor& meta = game.Metadata();
    mImage->SetVisible(true);
    mNoImage->SetVisible(false);
    if      (!meta.Image().IsEmpty())     mImage->setImage(meta.Image());
    else if (!meta.Thumbnail().IsEmpty()) mImage->setImage(meta.Thumbnail());
    else
    {
      mImage->SetVisible(false);
      mNoImage->SetVisible(true);
    }
    Grid().onSizeChanged();
  }
}

void GuiInfoPopupSeamlessScraper::SetScrapeEnd()
{
  if (Initialized())
  {
    String msg("Scraping completed!\n\n");
    mText->setVerticalAlignment(TextAlignment::Top);
    mText->setSize(Grid().getColWidth(1), Grid().getRowHeight(0));
    mText->setText(msg);
    Grid().onSizeChanged();
  }
}

void GuiInfoPopupSeamlessScraper::ScrapingStageCompleted(FileData* game, IScraperEngineStage::Stage stage,
                                                         MetadataType changes)
{
  (void)stage;
  (void)changes;
  if (mGamesToScrape.Contains(game))
  {
    SetScrapeResult(*game, mCounter + 1, mTotal);
    if (stage == IScraperEngineStage::Stage::Completed && ++mCounter >= mTotal)
    {
      SetScrapeEnd();
      mTotal = mCounter = 0;
      Stop(5000);
    }
  }
}

void GuiInfoPopupSeamlessScraper::AddGames(FileData::List& games)
{
  if (mTotal == 0)
  {
    // New scrape
    mCounter = 0;
    mTotal = games.Count();
    mGamesToScrape = games;
  }
  else
  {
    // Add games to current scrape
    mTotal += games.Count();
    mGamesToScrape.AddItems(games.BufferReadOnly(), games.Count());
    Restart();
  }

  Restart();
  // Pops up or restart the UI
  mWindow.InfoPopupAdd(this, true);
  // Call the scraper
  ScraperSeamless::Instance().Push(games, this);
}
