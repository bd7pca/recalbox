//
// Created by bkg2k on 21/10/24.
//

#include "MenuBuilder.h"
#include "Upgrade.h"
#include "MenuProvider.h"
#include "guis/GuiMsgBox.h"
#include "guis/GuiInfoPopup.h"
#include "MainRunner.h"
#include "guis/menus/tasks/MenuTaskRefreshConnection.h"
#include "guis/menus/tasks/MenuTaskRefreshIp.h"
#include "guis/menus/tasks/MenuTaskRefreshSsid.h"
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
  bool bootConf = false;

  // Check reboot/relaunch
  for(const auto& link : mItemsLinks)
    if (link.first->HasChanged())
    {
      reboot |= link.second->Reboot();
      relaunch |= link.second->Relaunch();
      bootConf |= link.second->BootConf();
    }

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

  if (bootConf)
  {
    RecalboxSystem::MakeBootReadWrite();
    Files::CopyFile(mConf.FilePath(), Path("/boot/recalbox-backup.conf"));
    RecalboxSystem::MakeBootReadOnly();
  }

  // Stop background tasks
  for(IMenuBackgroundTask* task : mTasks)
    task->TaskStop();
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
  bool isBeta =
    #if defined(BETA) || defined(DEBUG)
    true
  #else
    false
  #endif
    ;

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
  if (identifier == "virtual"     ) return mProvider.System() != nullptr ? mProvider.System()->IsVirtual() : false;
  if (identifier == "arcade"      ) return mProvider.System() != nullptr ? mProvider.System()->IsArcade() : false;
  if (identifier == "port"        ) return mProvider.System() != nullptr ? mProvider.System()->IsPorts() : false;
  if (identifier == "console"     ) return mProvider.System() != nullptr ? mProvider.System()->Descriptor().Type() == SystemDescriptor::SystemType::Console : false;
  if (identifier == "handheld"    ) return mProvider.System() != nullptr ? mProvider.System()->Descriptor().Type() == SystemDescriptor::SystemType::Handheld : false;
  if (identifier == "computer"    ) return mProvider.System() != nullptr ? mProvider.System()->Descriptor().Type() == SystemDescriptor::SystemType::Computer : false;
  if (identifier == "fantasy"     ) return mProvider.System() != nullptr ? mProvider.System()->Descriptor().Type() == SystemDescriptor::SystemType::Fantasy : false;
  if (identifier == "engine"      ) return mProvider.System() != nullptr ? mProvider.System()->Descriptor().Type() == SystemDescriptor::SystemType::Engine : false;
  if (identifier == "favorite"    ) return mProvider.System() != nullptr ? mProvider.System()->IsFavorite() : false;
  if (identifier == "lastplayed"  ) return mProvider.System() != nullptr ? mProvider.System()->IsLastPlayed() : false;
  if (identifier == "bartop"      ) return mResolver.IsBartopModeOrHigher();
  if (identifier == "nomenu"      ) return mResolver.IsNoMenuMode();
  // All direct accesses below MUST be moved into the global resolver interface
  if (identifier == "kodi"        ) return mConf.GetKodiEnabled();
  if (identifier == "shutdownmenu") return Case::CurrentCase().CanShutdownFromMenu();
  if (identifier == "extradevices") return mProvider.SystemManager().GetMountMonitor().AllMountPoints().size() > 1;
  if (identifier == "patron"      ) return PatronInfo::Instance().IsPatron();
  if (identifier == "beta"        ) return isBeta;
  if (identifier == "pcboard"     ) return ({ BoardType t = Board::Instance().GetBoardType(); t == BoardType::PCx64 || t == BoardType::PCx86; });
  if (identifier == "pi02board"   ) return ({ BoardType t = Board::Instance().GetBoardType(); t == BoardType::Pi02; });
  if (identifier == "pi3board"    ) return ({ BoardType t = Board::Instance().GetBoardType(); t == BoardType::Pi3 || t == BoardType::Pi3plus; });
  if (identifier == "pi4board"    ) return ({ BoardType t = Board::Instance().GetBoardType(); t == BoardType::Pi4 || t == BoardType::Pi400; });
  if (identifier == "pi5board"    ) return ({ BoardType t = Board::Instance().GetBoardType(); t == BoardType::Pi5; });
  if (identifier == "vulcan"      ) return Board::Instance().HasVulkanSupport();

  { LOGT(LogDebug) << "[Theme] Unknown identifier " << identifier << ". False evaluation assumed."; }
  return false;
}

void MenuBuilder::BuildMenuItems()
{
  for(const ItemDefinition& item : mDefinition.mItems)
  {
    // Add item
    switch (item.Category())
    {
      case ItemDefinition::ItemCategory::SubMenu:
      {
        // Get sub menu numeric id & definition
        int intID = 0;
        MenuDefinition* menu = mProvider.SubmenuIntegerIDFromStringID(item.MenuId(), intID);
        if (menu == nullptr) { LOG(LogError) << "[MenuProvider] Unknown submenu identifier '" << item.MenuId() << "' in menu captioned " << mDefinition.mCaption; break; }
        // Condition?
        if (!menu->mCondition.empty() && !SimpleExpressionEvaluator(*this).Evaluate(menu->mCondition)) break;
        // Ok, create
        if (menu->mIcon != MenuThemeData::MenuIcons::Type::Unknown)
          AddSubMenu(_S(menu->mCaption), menu->mIcon, intID, &mProvider, _S(menu->mHelp), mProvider.IsMenuUnselectable(item.MenuId()), _S(menu->mUnselectableHelp));
        else
          AddSubMenu(_S(menu->mCaption), intID, &mProvider, _S(menu->mHelp), mProvider.IsMenuUnselectable(item.MenuId()), _S(menu->mUnselectableHelp));
        break;
      }
      case ItemDefinition::ItemCategory::Item:
      {
        // Condition?
        if (item.HasCondition() && !SimpleExpressionEvaluator(*this).Evaluate(item.Condition())) break;
        AddItem(item);
        break;
      }
      case ItemDefinition::ItemCategory::Header:
      {
        AddHeader(item.Caption(this));
        break;
      }
      default:
      { LOG(LogFatal) << "[MenuProvider] Unknown menu item !"; }
    }
  }

  if (Count() == 0)
    Menu::AddText("EMPTY MENU", "CHECK MENU.XML!");
  else
    for(IMenuBackgroundTask* task : mTasks)
      task->TaskStart();
}

void MenuBuilder::AddItem(const ItemDefinition& item)
{
  bool isBeta =
    #if defined(BETA) || defined(DEBUG)
    true
    #else
    false
  #endif
  ;

  switch(item.Type())
  {
    // Version & platform
    case MenuItemType::RecalboxVersion: { AddText(item, mProvider.GetVersionString()); break; }
    case MenuItemType::UsedShare:
    {
      const StorageDevices::Device& share = mProvider.StorageDevices().GetStorageDevices().front();
      String text = _S((_F("{0} free of {1}") / share.HumanFree() / share.HumanSize())());
      AddBar(item, text, (float)share.Free / (float)share.Size, false);
      break;
    }
    case MenuItemType::StorageDevice:
    {
      // Storage device
      int currentIndex = 0;
      SelectorEntry<StorageDevices::Device>::List list = mProvider.GetStorageEntries(currentIndex);
      if (!list.empty())
        AddList<StorageDevices::Device>(item, list, list[currentIndex].mValue, list[currentIndex].mValue, false);
      break;
    }
    case MenuItemType::DeviceList: break;
    case MenuItemType::Language: { AddList<String>(item, mProvider.GetCultureEntries(), mConf.GetSystemLanguage(), "en_US", false); break; }
    case MenuItemType::TimeZone: { AddList<String>(item, mProvider.GetTimeZones(), mConf.GetSystemLanguage(), "UTC", false); break; }
    case MenuItemType::Keyboard: { AddList<String>(item, mProvider.GetKeyboardEntries(), mConf.GetSystemKbLayout(), "us", false); break; }
    case MenuItemType::Shutdown: /* fallthrough to Restart */
    case MenuItemType::FastShutdown: /* fallthrough to Restart */
    case MenuItemType::Restart: { AddAction(item, "", true, false); break; }
    case MenuItemType::RunKodi: { AddAction(item, "RUN", true, false); break; }
    case MenuItemType::OpenLobby: { AddAction(item, "OPEN", true, false); break; }
    case MenuItemType::EnableKodi: { AddSwitch(item, mConf.GetKodiEnabled(), false); break; }
    case MenuItemType::KodiResolution: { AddList<String>(item, mProvider.GetKodiResolutionsEntries(), !mConf.IsDefinedKodiVideoMode() ? String::Empty : mConf.GetKodiVideoMode(), String::Empty, false); break; }
    case MenuItemType::KodiOnStartup: { AddSwitch(item, mConf.GetKodiAtStartup(), false); break; }
    case MenuItemType::KodiOnX: { AddSwitch(item, mConf.GetKodiXButton(), false); break; }
    case MenuItemType::CheckBios: { AddAction(item, "CHECK", true, false); break; }
    case MenuItemType::ShowLicense: { AddAction(item, "SHOW", true, false); break; }
    case MenuItemType::ScrapeFrom: { AddList<ScraperType>(item, mProvider.GetScrapersEntries(), mConf.GetScraperSource(), ScraperType::ScreenScraper, false); break; }
    case MenuItemType::ScrapeAuto: { AddSwitch(item, mConf.GetScraperAuto(), false); break; }
    case MenuItemType::ScrapeOptionNameFrom: { AddList<ScraperNameOptions>(item, mProvider.GetScraperNameOptionsEntries(), mConf.GetScraperNameOptions(), ScraperNameOptions::GetFromScraper, false); break; }
    case MenuItemType::ScrapeOptionImage: { AddList<ScreenScraperEnums::ScreenScraperImageType>(item, mProvider.GetScraperImagesEntries(), mConf.GetScreenScraperMainMedia(), ScreenScraperEnums::ScreenScraperImageType::MixV2, false); break; }
    case MenuItemType::ScrapeOptionVideo: { AddList<ScreenScraperEnums::ScreenScraperVideoType>(item, mProvider.GetScraperVideosEntries(), mConf.GetScreenScraperVideo(), ScreenScraperEnums::ScreenScraperVideoType::None, false); break; }
    case MenuItemType::ScrapeOptionThumb: { AddList<ScreenScraperEnums::ScreenScraperImageType>(item, mProvider.GetScraperThumbnailsEntries(), mConf.GetScreenScraperThumbnail(), ScreenScraperEnums::ScreenScraperImageType::None, false); break; }
    case MenuItemType::ScrapeOptionRegionPriority: { AddList<ScreenScraperEnums::ScreenScraperRegionPriority>(item, mProvider.GetScraperRegionOptionsEntries(), mConf.GetScreenScraperRegionPriority(), ScreenScraperEnums::ScreenScraperRegionPriority::DetectedRegion, false); break; }
    case MenuItemType::ScrapeOptionRegionFavorite: { AddList<Regions::GameRegions>(item, mProvider.GetScraperRegionsEntries(), mConf.GetScreenScraperRegion(), Regions::GameRegions::WOR, false); break; }
    case MenuItemType::ScrapeOptionLanguageFavorite: { AddList<Languages>(item, mProvider.GetScraperLanguagesEntries(), LanguagesTools::GetScrapingLanguage(), Languages::EN, false); break; }
    case MenuItemType::ScrapeOptionManual: { AddSwitch(item, mConf.GetScreenScraperWantManual(), false); break; }
    case MenuItemType::ScrapeOptionMap: { AddSwitch(item, mConf.GetScreenScraperWantMaps(), false); break; }
    case MenuItemType::ScrapeOptionP2K: { AddSwitch(item, mConf.GetScreenScraperWantP2K(), false); break; }
    case MenuItemType::ScrapeOptionUsername:
    {
      if (!mItemsTypes.contains(MenuItemType::ScrapeFrom)) { LOG(LogError) << "[MenuBuilder] MenuItemType::ScrapeOptionUsername must be created AFTER MenuItemType::ScrapeFrom."; }
      ScraperType type = mItemsTypes[MenuItemType::ScrapeFrom]->AsList<ScraperType>()->SelectedValue();
      AddEditor(item, mProvider.GetScraperLogin(type), false, mProvider.HasScraperCredentials(type));
      break;
    }
    case MenuItemType::ScrapeOptionPassword:
    {
      if (!mItemsTypes.contains(MenuItemType::ScrapeFrom)) { LOG(LogError) << "[MenuBuilder] MenuItemType::ScrapeOptionPassword must be created AFTER MenuItemType::ScrapeFrom."; }
      ScraperType type = mItemsTypes[MenuItemType::ScrapeFrom]->AsList<ScraperType>()->SelectedValue();
      AddEditor(item, mProvider.GetScraperPassword(type), false, mProvider.HasScraperCredentials(type));
      break;
    }
    case MenuItemType::ScrapeFilter: { AddList<ScrapingMethod>(item, mProvider.GetScrapingMethods(), mProvider.ScraperData().mMethod, ScrapingMethod::AllIfNothingExists, false); break; }
    case MenuItemType::ScrapeSystems: { AddMultiList<SystemData*>(item, mProvider.GetScrapableSystemsEntries(), false); break; }
    case MenuItemType::ScrapeRun: { AddAction(item, "RUN", true, false); break; }
    case MenuItemType::Rewind: { AddSwitch(item, mConf.GetGlobalRewind(), false); break; }
    case MenuItemType::SoftPatching: { AddList<RecalboxConf::SoftPatching>(item, mProvider.GetSoftpatchingEntries(), mConf.GetGlobalSoftpatching(), RecalboxConf::SoftPatching::Disable, false); break; }
    case MenuItemType::ShowSaveStates: { AddSwitch(item, mConf.GetGlobalAutoSave(), false); break; }
    case MenuItemType::AutoSave: { AddSwitch(item, mConf.GetGlobalAutoSave(), false); break; }
    case MenuItemType::PressTwice: { AddSwitch(item, mConf.GetGlobalQuitTwice(), false); break; }
    case MenuItemType::SuperGameboyMode: { AddList<String>(item, mProvider.GetSuperGameBoyEntries(), mConf.GetSuperGameBoy(), "gb", false); break; }
    case MenuItemType::GameRatio: { AddList<String>(item, mProvider.GetRatioEntries(), mConf.GetGlobalRatio(), "auto", false); break; }
    case MenuItemType::RecalboxOverlays: { AddSwitch(item, mConf.GetGlobalRecalboxOverlays(), false); break; }
    case MenuItemType::Smooth: { AddSwitch(item, mConf.GetGlobalSmooth(), false); break;}
    case MenuItemType::IntegerScale:
    case MenuItemType::IntegerScaleCrt: { AddSwitch(item, mConf.GetGlobalIntegerScale(), false); break; }
    case MenuItemType::ShaderSet: { AddList<String>(item, mProvider.GetShaderPresetsEntries(), mConf.GetGlobalShaderSet(), "none", false); break; }
    case MenuItemType::AdvancedShaders:{ AddList<String>(item, mProvider.GetShadersEntries(), mConf.GetGlobalShaders(), "", false); break; }
    case MenuItemType::HDMode:{ AddSwitch(item, mConf.GetGlobalHDMode(), false); break; }
    case MenuItemType::WideScreen: { AddSwitch(item, mConf.GetGlobalWidescreenMode(), false); break; }
    case MenuItemType::VulkanDriver: { AddSwitch(item, mConf.GetGlobalVulkanDriver(), false); break; }
    case MenuItemType::Retroachievements: { AddSwitch(item, mConf.GetRetroAchievementOnOff(), false); break; }
    case MenuItemType::RetroachievementsHardcore: { AddSwitch(item, mConf.GetRetroAchievementHardcore(), false); break; }
    case MenuItemType::RetroachievementsUsername: { AddEditor(item, mConf.GetRetroAchievementLogin(), false, false); break; }
    case MenuItemType::RetroachievementsPassword: { AddEditor(item, mConf.GetRetroAchievementPassword(), true, false); break; }
    case MenuItemType::Netplay: { AddSwitch(item, mConf.GetNetplayEnabled(), false); break; }
    case MenuItemType::NetplayNickname: { AddEditor(item, mConf.GetNetplayLogin(), false, false); break; }
    case MenuItemType::NetplayPort: { AddEditor(item, String(mConf.GetNetplayPort()), false, false); break; }
    case MenuItemType::NetplayRelay: { AddList<RecalboxConf::Relay>(item, mProvider.GetMitmEntries(), mConf.GetNetplayRelay(), RecalboxConf::Relay::None, false); break; }
    case MenuItemType::HashRoms: { AddAction(item, "RUN", true, false); break; }
    case MenuItemType::UpdateCheck: { AddSwitch(item, mConf.GetUpdatesEnabled(), false); break; }
    case MenuItemType::UpdateAvailable: { AddText(item, Upgrade::Instance().PendingUpdate() ? _("YES").Append(" (").Append(Upgrade::Instance().NewVersion()).Append(')') : _("NO")); break; }
    case MenuItemType::UpdateChangelog: { AddAction(item, "SHOW", true, !Upgrade::Instance().PendingUpdate()); break; }
    case MenuItemType::UpdateStart: { AddAction(item, "GO!", true, !Upgrade::Instance().PendingUpdate()); break; }
    case MenuItemType::UpdateType: { if (isBeta || PatronInfo::Instance().IsPatron()) AddList<RecalboxConf::UpdateType>(item, mProvider.GetUpdateTypeEntries(), mConf.GetUpdateType(), RecalboxConf::UpdateType::Stable, false); break; }
    case MenuItemType::UpdateCheckNow: { AddAction(item, _("CHECK"), true, false); break; }
    case MenuItemType::NetworkStatus: { AddTask(new MenuTaskRefreshConnection(*AddText(item, _("NOT CONNECTED")))); break; }
    case MenuItemType::NetworkIP: { AddTask(new MenuTaskRefreshIP(*AddText(item, _("UNAVAILABLE")))); break; }
    case MenuItemType::NetworkHostname: { AddEditor(item, mConf.GetHostname(), false, false); break; }
    case MenuItemType::NetworkEnableWIFI: { AddSwitch(item, mConf.GetWifiEnabled(), false); break; }
    case MenuItemType::NetworkPickSSID: { AddTask(new MenuTaskRefreshSSID(*AddList<String>(item, { { _("NO WIFI ACCESS POINT"), String::Empty } }, String::Empty, String::Empty, false))); break; }
    case MenuItemType::NetworkSSID: { AddEditor(item, mConf.GetWifiSSID(), false, false); break; }
    case MenuItemType::NetworkPassword: { AddEditor(item, mConf.GetWifiKey(), true, false); break; }
    case MenuItemType::NetworkWPS: { AddAction(item, _("CONNECT"), true, false); break; }
    case MenuItemType::_Error_:
    default: { LOG(LogError) << "[MenuProvider] Cannot create menu item: " << (int)item.Type(); break; }
  }
}

void MenuBuilder::CheckDuplicate(const ItemDefinition& item)
{
  if (mItemsTypes.contains(item.Type()))
    { LOG(LogFatal) << "[MenuBuildert] Item of type " << (int)item.Type() << " captionned '" << item.RawCaption() << "' is duplicated in current menu!"; }
}

ItemText* MenuBuilder::AddText(const ItemDefinition& item, const String& text)
{
  CheckDuplicate(item);
  ItemText* object = Menu::AddText(item.Caption(this), text, item.Help());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

ItemBar* MenuBuilder::AddBar(const ItemDefinition& item, const String& text, float ratio, bool grayed)
{
  CheckDuplicate(item);
  ItemBar* object = Menu::AddBar(item.Caption(this), text, ratio, item.Help(), grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

ItemAction* MenuBuilder::AddAction(const ItemDefinition& item, const String& action, bool positive, bool grayed)
{
  CheckDuplicate(item);
  ItemAction* object = Menu::AddAction(item.Icon(), item.Caption(this), _S(action), (int)item.Type(), positive, &mProvider, item.Help(), grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

ItemSwitch* MenuBuilder::AddSwitch(const ItemDefinition& item, bool state, bool grayed)
{
  CheckDuplicate(item);
  ItemSwitch* object = Menu::AddSwitch(item.Caption(this), state, (int)item.Type(), &mProvider, item.Help(), grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

ItemEditable* MenuBuilder::AddEditor(const ItemDefinition& item, const String& editTitle, const String& text, bool masked, bool grayed)
{
  CheckDuplicate(item);
  ItemEditable* object = AddEditable(editTitle, item.Caption(this), text, (int)item.Type(), &mProvider, item.Help(), masked, grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

ItemEditable* MenuBuilder::AddEditor(const ItemDefinition& item, const String& text, bool masked, bool grayed)
{
  CheckDuplicate(item);
  ItemEditable* object = AddEditable(item.Caption(this), text, (int)item.Type(), &mProvider, item.Help(), masked, grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

template<class T>
ItemSelector<T>* MenuBuilder::AddList(const ItemDefinition& item, const SelectorEntry<T>::List& values, const T& value, const T& defaultValue, bool grayed)
{
  CheckDuplicate(item);
  ItemSelector<T>* object = Menu::AddList<T>(item.Caption(this), (int)item.Type(), &mProvider, values, value, defaultValue, item.Help(), grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

template<class T>
ItemSelector<T>* MenuBuilder::AddMultiList(const ItemDefinition& item, const SelectorEntry<T>::List& values, bool grayed)
{
  CheckDuplicate(item);
  ItemSelector<T>* object = Menu::AddMultiList<T>(item.Caption(this), (int)item.Type(), &mProvider, values, item.Help(), grayed, item.UnselectableHelp());
  mItemsLinks[object] = &item;
  mItemsTypes[item.Type()] = object;
  return object;
}

