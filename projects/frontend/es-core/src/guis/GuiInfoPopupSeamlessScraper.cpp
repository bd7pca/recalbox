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

String GuiInfoPopupSeamlessScraper::mTextTemplate("Scraping game... %COUNT% yet to go.\n%SYSTEM%\n%NAME%");

GuiInfoPopupSeamlessScraper::GuiInfoPopupSeamlessScraper(WindowManager& window)
  : StaticLifeCycleControler("SeamlessUI")
  , GuiInfoPopupBase(window, true, -1, PopupType::Scraper, 3, 1, Renderer::Instance().Is480pOrLower() ? 1.f : 1.6f)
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
  mImage       = std::make_shared<ImageComponent>(window);
  mNoImage     = std::make_shared<ImageComponent>(window);

  grid.setEntry(mIcon       , Vector2i(0, 0), false, false);
  grid.setEntry(mText       , Vector2i(1, 0), false, false);
  grid.setEntry(mImage      , Vector2i(2, 0), false, false);
  grid.setEntry(mNoImage    , Vector2i(2, 0), false, false);

  mText->setSize(maxWidth - mIcon->getSize().y(), 0);
  float msgHeight = Math::min(maxHeight, Math::max(mText->getSize().y(), mIcon->getSize().y()));
  grid.setColWidthPerc(0, (float)(mIcon->getFont()->getSize() + paddingX) / maxWidth);
  grid.setColWidthPerc(2, (msgHeight * 1.5f) / maxWidth);
  mImage->setResize(0.f, msgHeight * 0.9f);
  mNoImage->setResize(0.f, msgHeight * 0.9f);
  mNoImage->setImage(Path(":/no_image.png"));

  mText->setText("Scraper starting...");

  return msgHeight * 1.16f;
}

void GuiInfoPopupSeamlessScraper::SetScrapeResult(const FileData& game, int value)
{
  if (Initialized())
  {
    String msg(mTextTemplate);
    msg.Replace("%COUNT%", String(value))
       .Replace("%NAME%", game.Metadata().Name())
       .Replace("%SYSTEM%", game.System().FullName());
    mText->setVerticalAlignment(TextAlignment::Top);
    mText->setSize(Grid().getColWidth(1), Grid().getRowHeight(0));
    mText->setText(msg);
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

void GuiInfoPopupSeamlessScraper::ScrapingStageCompleted(FileData* game, IScraperEngineStage::Stage stage, MetadataType changes)
{
  (void)stage;
  (void)changes;
  SetScrapeResult(*game, (int)mGamesToScrape.size());
  if (mGamesToScrape.contains(game))
  {
    mGamesToScrape.erase(game);
    if (mGamesToScrape.empty())
    {
      SetScrapeEnd();
      Stop(5000);
    }
  }
}

void GuiInfoPopupSeamlessScraper::AddGames(FileData::List& games)
{
  // New scrape
  for(FileData* game : games)
    mGamesToScrape.insert(game);

  Restart();
  // Pops up or restart the UI
  mWindow.InfoPopupAdd(this, true);
  // Call the scraper
  ScraperSeamless::Instance().Push(games, this);
}
