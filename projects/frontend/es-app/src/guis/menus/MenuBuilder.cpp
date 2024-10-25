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
#include <guis/menus/base/ItemAction.h>
#include <guis/menus/MenuProcessor.h>
#include <systems/SystemManager.h>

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
      case ItemDefinition::Type::Header: break;
      default:
      { LOG(LogError) << "[MenuProvider] Unknown menu item !"; }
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
      const StorageDevices::Device& share = mProcessor.StorageDevbices().GetStorageDevices().front();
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
    case MenuItemType::Shutdown:
    case MenuItemType::FastShutdown:
    case MenuItemType::Restart: { AddAction(item, "", true, false); break; }
    case MenuItemType::RunKodi: { AddAction(item, _("RUN"), true, false); break; }
    case MenuItemType::OpenLobby: { AddAction(item, _("OPEN"), true, false); break; }
    case MenuItemType::_Error_:
    default: { LOG(LogError) << "[MenuProvider] Unknown menu item: " << (int)item.mItemType; break; }
  }
}

void MenuBuilder::AddText(const ItemDefinition& item, const String& text)
{
  mItemsLinks[Menu::AddText(item.mCaption, text, item.mHelp)] = &item;
}

void MenuBuilder::AddBar(const ItemDefinition& item, const String& text, float ratio, bool grayed)
{
  mItemsLinks[Menu::AddBar(item.mCaption, text, ratio, item.mHelp, grayed, item.mUnselectableHelp)] = &item;
}

void MenuBuilder::AddAction(const ItemDefinition& item, const String& action, bool positive, bool grayed)
{
  mItemsLinks[Menu::AddAction(item.mCaption, action, (int)item.mItemType, positive, &mProcessor, item.mHelp, grayed, item.mUnselectableHelp)] = &item;
}

template<class T>
void MenuBuilder::AddList(const ItemDefinition& item, const SelectorEntry<T>::List& values, const T& value, const T& defaultValue, bool grayed)
{
  mItemsLinks[Menu::AddList<T>(item.mCaption, (int)item.mItemType, &mProcessor, values, value, defaultValue, item.mHelp, grayed, item.mUnselectableHelp)] = &item;
}
