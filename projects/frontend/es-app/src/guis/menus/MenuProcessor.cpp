//
// Created by bkg2k on 17/10/24.
//

#include "MenuProvider.h"
#include "MenuProcessor.h"
#include "MenuItemType.h"
#include "guis/GuiMsgBox.h"
#include "MainRunner.h"
#include "guis/GuiNetPlay.h"
#include <algorithm>

void MenuProcessor::SubMenuSelected(int id)
{
  mMenuProvider.ShowMenu(id, *mSystem, *mGame);
}

bool MenuProcessor::IsMenuUnselectable(const String& identifier)
{
  (void)identifier;
  return false;
}

/*
 * ================================================================================================================
 * SELECTOR ITEM GETTERS
 * ================================================================================================================
 */

SelectorEntry<StorageDevices::Device>::List MenuProcessor::GetStorageEntries(int& currentIndex)
{
 SelectorEntry<StorageDevices::Device>::List list;
  int index = 0;
  for(const StorageDevices::Device& device : mStorageDevices.GetStorageDevices())
  {
    String display = device.DisplayName;
    if (device.Size != 0)
      display.Append(" (").Append(_("Free"))
             .Append(' ').Append(device.HumanFree())
             .Append('/').Append(device.HumanSize()).Append(')');
    list.push_back({ display, device, device.Current });
    if (device.Current) currentIndex = index;
    index++;
  }
  return list;
}

SelectorEntry<String>::List MenuProcessor::GetCultureEntries()
{
  return SelectorEntry<String>::List
  ({
     { "اللغة العربية" , "ar_YE" },
     { "CATALÀ"        , "ca_ES" },
     { "čeština"       , "cs_CZ" },
     { "DEUTSCH"       , "de_DE" },
     { "DEUTSCH (CH)"  , "de_CH" },
     { "ελληνικά"      , "el_GR" },
     { "ENGLISH"       , "en_US" },
     { "ENGLISH (UK)"  , "en_GB" },
     { "ESPAÑOL"       , "es_ES" },
     { "EUSKARA"       , "eu_ES" },
     { "PERSIAN"       , "fa_IR" },
     { "FRANÇAIS"      , "fr_FR" },
     { "GALICIAN"      , "gl_ES" },
     { "MAGYAR"        , "hu_HU" },
     { "ITALIANO"      , "it_IT" },
     { "日本語"         , "ja_JP" },
     { "한국어"         , "ko_KR" },
     { "Lëtzebuergesch", "lb_LU" },
     { "latviešu"      , "lv_LV" },
     { "BOKMAL"        , "nb_NO" },
     { "NEDERLANDS"    , "nl_NL" },
     { "NORSK"         , "nn_NO" },
     { "POLSKI"        , "pl_PL" },
     { "PORTUGUES"     , "pt_BR" },
     { "ROMANIAN"      , "ro_RO" },
     { "Русский"       , "ru_RU" },
     { "SLOVAK"        , "sk_SK" },
     { "SVENSKA"       , "sv_SE" },
     { "TÜRKÇE"        , "tr_TR" },
     { "UKRAINIAN"     , "uk_UA" },
     { "简体中文"       , "zh_CN" },
     { "正體中文"       , "zh_TW" },
   });
}

SelectorEntry<String>::List MenuProcessor::GetKeyboardEntries()
{
  return SelectorEntry<String>::List
  ({
     { "DE (German QWERTZ)"  , "de" },
     { "DK (Denmark QWERTY)" , "dk" },
     { "ES (Spanish QWERTY)" , "es" },
     { "FR (French AZERTY)"  , "fr" },
     { "IT (Italian QWERTY)" , "it" },
     { "US (Standard QWERTY)", "us" },
   });
}

SelectorEntry<String>::List MenuProcessor::GetTimeZones()
{
  // Get timezones
  static Path timezoneRoot("/usr/share/zoneinfo/posix");
  Path::PathList timezones = timezoneRoot.RecurseDirectoryContent(false);
  // Remove base path
  bool dummy;
  for(Path& tz : timezones) tz = tz.MakeRelative(timezoneRoot, dummy);
  // Sort
  std::sort(timezones.begin(), timezones.end());

  // Build final structure
  SelectorEntry<String>::List result;
  for(Path& tz : timezones)
    result.push_back({ tz.ToString(), String(tz.ToString()).Replace('/', " - ", 3) });

  return result;
}

/*
 * ================================================================================================================
 * MENU EVENT PROCESSING
 * ================================================================================================================
 */

void MenuProcessor::MenuSingleChanged(int id, int index, const String& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::RecalboxVersion:
    case MenuItemType::UsedShare:
    case MenuItemType::StorageDevice:
    case MenuItemType::DeviceList: break;
    case MenuItemType::Language: RecalboxConf::Instance().SetSystemLanguage(value).Save(); break;
    case MenuItemType::TimeZone: RecalboxConf::Instance().SetSystemTimezone(value).Save(); break;
    case MenuItemType::Keyboard: RecalboxConf::Instance().SetSystemKbLayout(value).Save(); break;
    case MenuItemType::Shutdown:
    case MenuItemType::FastShutdown:
    case MenuItemType::Restart:
    case MenuItemType::RunKodi:
    case MenuItemType::OpenLobby:
    case MenuItemType::_Error_:
    default: { LOG(LogError) << "[MenuProcessor] Invalid menu id !"; break; }
  }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const StorageDevices::Device& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::RecalboxVersion:
    case MenuItemType::UsedShare: break;
    case MenuItemType::StorageDevice: mStorageDevices.SetStorageDevice(value); break;
    case MenuItemType::DeviceList:
    case MenuItemType::Language:
    case MenuItemType::TimeZone:
    case MenuItemType::Keyboard:
    case MenuItemType::Shutdown:
    case MenuItemType::FastShutdown:
    case MenuItemType::Restart:
    case MenuItemType::RunKodi:
    case MenuItemType::OpenLobby:
    case MenuItemType::_Error_:
    default: { LOG(LogError) << "[MenuProcessor] Invalid menu id !"; break; }
  }
}

void MenuProcessor::MenuActionTriggered(int id)
{
  switch((MenuItemType)id)
  {
    case MenuItemType::RecalboxVersion:
    case MenuItemType::UsedShare:
    case MenuItemType::StorageDevice:
    case MenuItemType::DeviceList:
    case MenuItemType::Language:
    case MenuItemType::TimeZone:
    case MenuItemType::Keyboard:
    case MenuItemType::Shutdown: mWindow.pushGui(new GuiMsgBox(mWindow, _("REALLY SHUTDOWN?"), _("YES"), []{ MainRunner::RequestQuit(MainRunner::ExitState::Shutdown); }, _("NO"), nullptr)); break;
    case MenuItemType::FastShutdown: mWindow.pushGui(new GuiMsgBox(mWindow, _("REALLY SHUTDOWN WITHOUT SAVING METADATAS?"), _("YES"), []{ MainRunner::RequestQuit(MainRunner::ExitState::FastShutdown); }, _("NO"), nullptr)); break;
    case MenuItemType::Restart: mWindow.pushGui(new GuiMsgBox(mWindow, _("REALLY RESTART?"), _("YES"), []{ MainRunner::RequestQuit(MainRunner::ExitState::NormalReboot); }, _("NO"), nullptr)); break;
    case MenuItemType::RunKodi: if (!GameRunner::Instance().RunKodi()) { LOG(LogWarning) << "[Kodi] Kodi terminated with non-zero result!"; } break;
    case MenuItemType::OpenLobby: mWindow.pushGui(new GuiNetPlay(mWindow, mSystemManager)); /*Close();*/ break;
    case MenuItemType::_Error_:
    default: { LOG(LogError) << "[MenuProcessor] Invalid menu id !"; break; }
  }
}
