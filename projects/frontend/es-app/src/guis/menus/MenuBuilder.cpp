//
// Created by bkg2k on 21/10/24.
//

#include "MenuBuilder.h"
#include "Upgrade.h"
#include "MenuProvider.h"
#include "guis/GuiMsgBox.h"
#include "guis/GuiInfoPopup.h"
#include "MainRunner.h"
#include <guis/menus/base/ItemText.h>
#include <guis/menus/base/ItemSelector.h>
#include <guis/menus/base/ItemBar.h>
#include <guis/menus/base/ItemSwitch.h>
#include <guis/menus/base/ItemAction.h>
#include <guis/menus/base/ItemEditable.h>
#include <guis/menus/MenuProcessor.h>
#include <systems/SystemManager.h>
#include <patreon/PatronInfo.h>

MenuBuilder::~MenuBuilder()
{
  bool reboot = false;
  bool relaunch = false;

  // Check reboot/relaunch
  for(const auto& link : mItemsLinks)
    if (link.first->HasChanged())
      reboot |= link.second->mReboot,
      relaunch |= link.second->mRelaunch;

  if (reboot)
  {
    mWindow.pushGui(new GuiMsgBox(mWindow, _("THE SYSTEM WILL NOW REBOOT"),
                                  _("OK"), []{ MainRunner::RequestQuit(MainRunner::ExitState::NormalReboot); },
                                  _("LATER"), std::bind(MenuBuilder::RebootPending, &mWindow)));
  }
  else if (relaunch)
  {
    mWindow.pushGui(
      new GuiMsgBox(mWindow, _("Recalbox interface must restart to apply your changes."),
                    _("OK"), []{ MainRunner::RequestQuit(MainRunner::ExitState::Relaunch, true); },
                    _("LATER"), std::bind(MenuBuilder::RebootPending, &mWindow)));
  }
}

void MenuBuilder::RebootPending(WindowManager* window)
{
  static bool pending = false;
  if (!pending)
  {
    window->InfoPopupAdd(new GuiInfoPopup(*window, _("A reboot is required to apply pending changes."), 10000, PopupType::Reboot));
    pending = true;
  }
}

bool MenuBuilder::EvaluateIdentifier(const String& identifier)
{
  if (identifier == "crt"         ) return mResolver.HasCrt();
  if (identifier == "jamma"       ) return mResolver.HasJamma();
  if (identifier == "overscan"    ) return mResolver.HasCrt() && !mResolver.HasJamma();
  if (identifier == "tate"        ) return mResolver.IsTate();
  if (identifier == "tateright"   ) return mResolver.IsTateRight();
  if (identifier == "tateleft"    ) return mResolver.IsTateLeft();
  if (identifier == "qvga"        ) return mResolver.IsQVGA();
  if (identifier == "vga"         ) return mResolver.IsVGA();
  if (identifier == "hd"          ) return mResolver.IsHD();
  if (identifier == "fhd"         ) return mResolver.IsFHD();
  if (identifier == "virtual"     ) return mProcessor.System() != nullptr ? mProcessor.System()->IsVirtual() : false;
  if (identifier == "arcade"      ) return mProcessor.System() != nullptr ? mProcessor.System()->IsArcade() : false;
  if (identifier == "port"        ) return mProcessor.System() != nullptr ? mProcessor.System()->IsPorts() : false;
  if (identifier == "console"     ) return mProcessor.System() != nullptr ? mProcessor.System()->Descriptor().Type() == SystemDescriptor::SystemType::Console : false;
  if (identifier == "handheld"    ) return mProcessor.System() != nullptr ? mProcessor.System()->Descriptor().Type() == SystemDescriptor::SystemType::Handheld : false;
  if (identifier == "computer"    ) return mProcessor.System() != nullptr ? mProcessor.System()->Descriptor().Type() == SystemDescriptor::SystemType::Computer : false;
  if (identifier == "fantasy"     ) return mProcessor.System() != nullptr ? mProcessor.System()->Descriptor().Type() == SystemDescriptor::SystemType::Fantasy : false;
  if (identifier == "engine"      ) return mProcessor.System() != nullptr ? mProcessor.System()->Descriptor().Type() == SystemDescriptor::SystemType::Engine : false;
  if (identifier == "favorite"    ) return mProcessor.System() != nullptr ? mProcessor.System()->IsFavorite() : false;
  if (identifier == "lastplayed"  ) return mProcessor.System() != nullptr ? mProcessor.System()->IsLastPlayed() : false;
  if (identifier == "bartop"      ) return mResolver.IsBartopModeOrHigher();
  if (identifier == "nomenu"      ) return mResolver.IsNoMenuMode();
  if (identifier == "kodi"        ) return RecalboxConf::Instance().GetKodiEnabled();
  if (identifier == "shutdownmenu") return Case::CurrentCase().CanShutdownFromMenu();
  if (identifier == "extradevices") return mProcessor.SystemManager().GetMountMonitor().AllMountPoints().size() > 1;
  if (identifier == "patron"      ) return PatronInfo::Instance().IsPatron();

  { LOGT(LogDebug) << "[Theme] Unknown identifier " << identifier << ". False evaluation assumed."; }
  return false;
}

void MenuBuilder::BuildMenuItems()
{
  for(const ItemDefinition& item : mDefinition.mItems)
  {
    // Add item
    switch (item.mType)
    {
      case ItemDefinition::Type::SubMenu:
      {
        // Get sub menu numeric id & definition
        int intID = 0;
        MenuDefinition* menu = mProvider.SubmenuIntegerIDFromStringID(item.mMenuId, intID);
        if (menu == nullptr) { LOG(LogError) << "[MenuProvider] Unknown submenu identifier '" << item.mMenuId << "' in menu captioned " << mDefinition.mCaption; break; }
        // Condition?
        if (!menu->mCondition.empty() && !SimpleExpressionEvaluator(*this).Evaluate(menu->mCondition)) break;
        // Ok, create
        if (menu->mIcon != MenuThemeData::MenuIcons::Type::Unknown)
          AddSubMenu(menu->mCaption, menu->mIcon, intID, &mProcessor, menu->mHelp, mProcessor.IsMenuUnselectable(item.mMenuId), menu->mUnselectableHelp);
        else
          AddSubMenu(menu->mCaption, intID, &mProcessor, menu->mHelp, mProcessor.IsMenuUnselectable(item.mMenuId), menu->mUnselectableHelp);
        break;
      }
      case ItemDefinition::Type::Item:
      {
        // Condition?
        if (!item.mCondition.empty() && !SimpleExpressionEvaluator(*this).Evaluate(item.mCondition)) break;
        AddItem(item);
        break;
      }
      case ItemDefinition::Type::Header:
      {
        AddHeader(item.mCaption);
        break;
      }
      default:
      { LOG(LogFatal) << "[MenuProvider] Unknown menu item !"; }
    }
  }

  if (Count() == 0)
    Menu::AddText("EMPTY MENU", "CHECK MENU.XML!");
}

void MenuBuilder::AddItem(const ItemDefinition& item)
{
  switch(item.mItemType)
  {
    // Version & platform
    case MenuItemType::RecalboxVersion: { AddText(item, mProcessor.GetVersionString()); break; }
    case MenuItemType::UsedShare:
    {
      const StorageDevices::Device& share = mProcessor.StorageDevices().GetStorageDevices().front();
      String text = (_F("{0} free of {1}") / share.HumanFree() / share.HumanSize())();
      AddBar(item, text, (float)share.Free / (float)share.Size, false);
      break;
    }
    case MenuItemType::StorageDevice:
    {
      // Storage device
      int currentIndex = 0;
      SelectorEntry<StorageDevices::Device>::List list = mProcessor.GetStorageEntries(currentIndex);
      if (!list.empty())
        AddList<StorageDevices::Device>(item, list, list[currentIndex].mValue, list[currentIndex].mValue, false);
      break;
    }
    case MenuItemType::DeviceList: break;
    case MenuItemType::Language: { AddList<String>(item, mProcessor.GetCultureEntries(), RecalboxConf::Instance().GetSystemLanguage(), "en_US", false); break; }
    case MenuItemType::TimeZone: { AddList<String>(item, mProcessor.GetTimeZones(), RecalboxConf::Instance().GetSystemLanguage(), "UTC", false); break; }
    case MenuItemType::Keyboard: { AddList<String>(item, mProcessor.GetKeyboardEntries(), RecalboxConf::Instance().GetSystemKbLayout(), "us", false); break; }
    case MenuItemType::Shutdown: /* fallthrough to Restart */
    case MenuItemType::FastShutdown: /* fallthrough to Restart */
    case MenuItemType::Restart: { AddAction(item, "", true, false); break; }
    case MenuItemType::RunKodi: { AddAction(item, _("RUN"), true, false); break; }
    case MenuItemType::OpenLobby: { AddAction(item, _("OPEN"), true, false); break; }
    case MenuItemType::EnableKodi: { AddSwitch(item, RecalboxConf::Instance().GetKodiEnabled(), false); break; }
    case MenuItemType::KodiResolution: { AddList<String>(item, mProcessor.GetKodiResolutionsEntries(), !RecalboxConf::Instance().IsDefinedKodiVideoMode() ? String::Empty : RecalboxConf::Instance().GetKodiVideoMode(), String::Empty, false); break; }
    case MenuItemType::KodiOnStartup: { AddSwitch(item, RecalboxConf::Instance().GetKodiAtStartup(), false); break; }
    case MenuItemType::KodiOnX: { AddSwitch(item, RecalboxConf::Instance().GetKodiXButton(), false); break; }
    case MenuItemType::CheckBios: { AddAction(item, "CHECK", true, false); break; }
    case MenuItemType::ShowLicense: { AddAction(item, "SHOW", true, false); break; }
    case MenuItemType::ScrapeFrom: { AddList<ScraperType>(item, mProcessor.GetScrapersEntries(), RecalboxConf::Instance().GetScraperSource(), ScraperType::ScreenScraper, false); break; }
    case MenuItemType::ScrapeAuto: { AddSwitch(item, RecalboxConf::Instance().GetScraperAuto(), false); break; }
    case MenuItemType::ScrapeOptionNameFrom: { AddList<ScraperNameOptions>(item, mProcessor.GetScraperNameOptionsEntries(), RecalboxConf::Instance().GetScraperNameOptions(), ScraperNameOptions::GetFromScraper, false); break; }
    case MenuItemType::ScrapeOptionImage: { AddList<ScreenScraperEnums::ScreenScraperImageType>(item, mProcessor.GetScraperImagesEntries(), RecalboxConf::Instance().GetScreenScraperMainMedia(), ScreenScraperEnums::ScreenScraperImageType::MixV2, false); break; }
    case MenuItemType::ScrapeOptionVideo: { AddList<ScreenScraperEnums::ScreenScraperVideoType>(item, mProcessor.GetScraperVideosEntries(), RecalboxConf::Instance().GetScreenScraperVideo(), ScreenScraperEnums::ScreenScraperVideoType::None, false); break; }
    case MenuItemType::ScrapeOptionThumb: { AddList<ScreenScraperEnums::ScreenScraperImageType>(item, mProcessor.GetScraperThumbnailsEntries(), RecalboxConf::Instance().GetScreenScraperThumbnail(), ScreenScraperEnums::ScreenScraperImageType::None, false); break; }
    case MenuItemType::ScrapeOptionRegionPriority: { AddList<ScreenScraperEnums::ScreenScraperRegionPriority>(item, mProcessor.GetScraperRegionOptionsEntries(), RecalboxConf::Instance().GetScreenScraperRegionPriority(), ScreenScraperEnums::ScreenScraperRegionPriority::DetectedRegion, false); break; }
    case MenuItemType::ScrapeOptionRegionFavorite: { AddList<Regions::GameRegions>(item, mProcessor.GetScraperRegionsEntries(), RecalboxConf::Instance().GetScreenScraperRegion(), Regions::GameRegions::WOR, false); break; }
    case MenuItemType::ScrapeOptionLanguageFavorite: { AddList<Languages>(item, mProcessor.GetScraperLanguagesEntries(), LanguagesTools::GetScrapingLanguage(), Languages::EN, false); break; }
    case MenuItemType::ScrapeOptionManual: { AddSwitch(item, RecalboxConf::Instance().GetScreenScraperWantManual(), false); break; }
    case MenuItemType::ScrapeOptionMap: { AddSwitch(item, RecalboxConf::Instance().GetScreenScraperWantMaps(), false); break; }
    case MenuItemType::ScrapeOptionP2K: { AddSwitch(item, RecalboxConf::Instance().GetScreenScraperWantP2K(), false); break; }
    case MenuItemType::ScrapeOptionUsername:
    {
      if (!mItemsTypes.contains(MenuItemType::ScrapeFrom)) { LOG(LogError) << "[MenuBuilder] MenuItemType::ScrapeOptionUsername must be created AFTER MenuItemType::ScrapeFrom."; }
      ScraperType type = mItemsTypes[MenuItemType::ScrapeFrom]->AsList<ScraperType>()->SelectedValue();
      AddEditor(item, mProcessor.GetScraperLogin(type), false, mProcessor.HasScraperCredentials(type));
      break;
    }
    case MenuItemType::ScrapeOptionPassword:
    {
      if (!mItemsTypes.contains(MenuItemType::ScrapeFrom)) { LOG(LogError) << "[MenuBuilder] MenuItemType::ScrapeOptionPassword must be created AFTER MenuItemType::ScrapeFrom."; }
      ScraperType type = mItemsTypes[MenuItemType::ScrapeFrom]->AsList<ScraperType>()->SelectedValue();
      AddEditor(item, mProcessor.GetScraperPassword(type), false, mProcessor.HasScraperCredentials(type));
      break;
    }
    case MenuItemType::ScrapeFilter: { AddList<ScrapingMethod>(item, mProcessor.GetScrapingMethods(), ScrapingMethod::AllIfNothingExists, ScrapingMethod::AllIfNothingExists, false); break; }
    case MenuItemType::ScrapeSystems: { AddMultiList<SystemData*>(item, mProcessor.GetScrapableSystemsEntries(), false); break; }
    case MenuItemType::ScrapeRun: { AddAction(item, "RUN", true, false); break; }
    case MenuItemType::_Error_:
    default: { LOG(LogError) << "[MenuProvider] Unknown menu item: " << (int)item.mItemType; break; }
  }
}

void MenuBuilder::CheckDuplicate(const ItemDefinition& item)
{
  if (mItemsTypes.contains(item.mItemType))
    { LOG(LogFatal) << "[MenuBuildert] Item of type " << (int)item.mItemType << " captionned '" << item.mCaption << "' is duplicated in current menu!"; }
}

ItemText* MenuBuilder::AddText(const ItemDefinition& item, const String& text)
{
  CheckDuplicate(item);
  ItemText* object = Menu::AddText(item.mCaption, text, item.mHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

ItemBar* MenuBuilder::AddBar(const ItemDefinition& item, const String& text, float ratio, bool grayed)
{
  CheckDuplicate(item);
  ItemBar* object = Menu::AddBar(item.mCaption, text, ratio, item.mHelp, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

ItemAction* MenuBuilder::AddAction(const ItemDefinition& item, const String& action, bool positive, bool grayed)
{
  CheckDuplicate(item);
  ItemAction* object = /*item.mIcon == MenuThemeData::MenuIcons::Type::Unknown ?
                       Menu::AddAction(item.mCaption, action, (int)item.mItemType, positive, &mProcessor, item.mHelp, grayed, item.mUnselectableHelp) :*/
                       Menu::AddAction(item.mIcon, item.mCaption, action, (int)item.mItemType, positive, &mProcessor, item.mHelp, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

ItemSwitch* MenuBuilder::AddSwitch(const ItemDefinition& item, bool state, bool grayed)
{
  CheckDuplicate(item);
  ItemSwitch* object = Menu::AddSwitch(item.mCaption, state, (int)item.mType, &mProcessor, item.mHelp, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

ItemEditable* MenuBuilder::AddEditor(const ItemDefinition& item, const String& editTitle, const String& text, bool masked, bool grayed)
{
  CheckDuplicate(item);
  ItemEditable* object = AddEditable(editTitle, item.mCaption, text, (int)item.mItemType, &mProcessor, item.mHelp, masked, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

ItemEditable* MenuBuilder::AddEditor(const ItemDefinition& item, const String& text, bool masked, bool grayed)
{
  CheckDuplicate(item);
  ItemEditable* object = AddEditable(item.mCaption, text, (int)item.mItemType, &mProcessor, item.mHelp, masked, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

template<class T>
ItemSelector<T>* MenuBuilder::AddList(const ItemDefinition& item, const SelectorEntry<T>::List& values, const T& value, const T& defaultValue, bool grayed)
{
  CheckDuplicate(item);
  ItemSelector<T>* object = Menu::AddList<T>(item.mCaption, (int)item.mItemType, &mProcessor, values, value, defaultValue, item.mHelp, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

template<class T>
ItemSelector<T>* MenuBuilder::AddMultiList(const ItemDefinition& item, const SelectorEntry<T>::List& values, bool grayed)
{
  CheckDuplicate(item);
  ItemSelector<T>* object = Menu::AddMultiList<T>(item.mCaption, (int)item.mItemType, &mProcessor, values, item.mHelp, grayed, item.mUnselectableHelp);
  mItemsLinks[object] = &item;
  mItemsTypes[item.mItemType] = object;
  return object;
}

