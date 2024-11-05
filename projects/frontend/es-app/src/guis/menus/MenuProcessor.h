//
// Created by bkg2k on 17/10/24.
//
#pragma once

#include "systems/SystemData.h"
#include "games/FileData.h"
#include "MenuItemType.h"
#include "guis/menus/base/ISubMenuSelected.h"
#include "guis/menus/base/ISelectorChanged.h"
#include "guis/menus/base/IActionTriggered.h"
#include "guis/menus/base/ISwitchChanged.h"
#include "hardware/devices/storage/StorageDevices.h"
#include "guis/menus/base/SelectorEntry.h"
#include "Upgrade.h"
#include "ResolutionAdapter.h"
#include "scraping/scrapers/ScrapingMethod.h"
#include "guis/menus/base/IEditableChanged.h"
#include <guis/menus/base/ItemBase.h>

//! Forward declaration
class WindowManager;
class SystemManager;
class MenuProvider;
class MenuBuilder;

class MenuProcessor : public ISubMenuSelected
                    , public ISingleSelectorChanged<String>
                    , public ISingleSelectorChanged<StorageDevices::Device>
                    , public ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperImageType>
                    , public ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperVideoType>
                    , public ISingleSelectorChanged<ScreenScraperEnums::ScreenScraperRegionPriority>
                    , public ISingleSelectorChanged<Languages>
                    , public ISingleSelectorChanged<Regions::GameRegions>
                    , public ISingleSelectorChanged<ScraperNameOptions>
                    , public ISingleSelectorChanged<ScraperType>
                    , public ISingleSelectorChanged<ScrapingMethod>
                    , public ISingleSelectorChanged<RecalboxConf::SoftPatching>
                    , public IMultiSelectorChanged<SystemData*>
                    , public IActionTriggered
                    , public ISwitchChanged
                    , public IEditableChanged
{
};
