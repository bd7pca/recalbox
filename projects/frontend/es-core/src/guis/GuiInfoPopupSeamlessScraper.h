//
// Created by bkg2k on 26/03/2022.
//
// As part of the RECALBOX Project
// http://www.recalbox.com
//
#pragma once

#include <guis/GuiInfoPopupBase.h>
#include "scraping/scrapers/IScraperEngineStage.h"
#include <components/ComponentGrid.h>
#include <WindowManager.h>

// Forward declaration
class TextComponent;
class ProgressBarComponent;
class ImageComponent;

class GuiInfoPopupSeamlessScraper : public StaticLifeCycleControler<GuiInfoPopupSeamlessScraper>
                                  , private IScraperEngineStage
                                  , public GuiInfoPopupBase
{
  public:
    /*!
     * @brief Constructor
     * @param window Window manager
     */
    explicit GuiInfoPopupSeamlessScraper(WindowManager& window);

    //! Add game to scrape
    void AddGames(FileData::List& games);

  protected:
    float AddComponents(WindowManager& window, ComponentGrid& grid, float maxWidth, float maxHeight, int paddingX, int paddingY) override;

  private:
    //! Text template
    static String mTextTemplate;

    //! Message component
    std::shared_ptr<TextComponent> mText;
    //! Icon component
    std::shared_ptr<TextComponent> mIcon;
    //! Image component
    std::shared_ptr<ImageComponent> mImage;
    //! No Image
    std::shared_ptr<ImageComponent> mNoImage;
    //! Progress bar
    std::shared_ptr<ProgressBarComponent> mProgressBar;

    //! Game to scrape
    FileData::List mGamesToScrape;
    //! progression Counter
    int mCounter;
    //! progression total
    int mTotal;

    /*!
     * @brief Refresh game informations
     * @param game FileData
     * @param value current game
     * @param total total game
     */
    void SetScrapeResult(const FileData& game, int value, int total);

    /*!
     * @brief Scraping completed
     */
    void SetScrapeEnd();

    /*
     * IScraperEngineStage implementation
     */

    /*!
     * @brief Report scraping stage completion
     * @param game Target game
     * @param stage Last stage completed
     */
    void ScrapingStageCompleted(FileData* game, Stage stage, MetadataType changes) final;
};



