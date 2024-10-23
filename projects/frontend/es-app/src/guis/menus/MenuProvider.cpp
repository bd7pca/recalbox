//
// Created by bkg2k on 17/10/24.
//

#include "MenuProvider.h"
#include "RootFolders.h"
#include <systems/SystemManager.h>

void MenuProvider::DeserializeMenus()
{
  const Path xmlPath = RootFolders::TemplateRootFolder / "system/.emulationstation/menu.xml";
  String xml;
  if (!SecuredFile::LoadSecuredFile(false, xmlPath, Path::Empty, xml, "DefMenu", true))
    return;

  XmlDocument gameList;
  XmlResult result = gameList.load_string(xml.data());
  if (!result)
  {
    { LOG(LogError) << "[MenuProvider] Cannot parse " << xmlPath.ToString() << " file!"; }
    return;
  }

  XmlNode menus = gameList.child("menus");
  if (menus != nullptr)
    for (const XmlNode node: menus.children())
    {
      String name = node.name();
      if (name == "menu") DeserializeMenu(node, nullptr);
      else { LOG(LogError) << "[MenuProvider] Unknown menu node \"" << name << "\", skipping."; }
    }
  else { LOG(LogError) << "[MenuProvider] No menu definition in \"" << xmlPath; }

  // Post-processing
  CheckMenuReferences();
  BuildMenuIdentifiers();

  { LOG(LogInfo) << "[MenuProvider] " << mMenuDefinitions.size() << " menu definitions loaded."; }
}

void MenuProvider::DeserializeMenu(const XmlNode& menu, std::vector<ItemDefinition>* parentItems)
{
  String id = Xml::AttributeAsString(menu, "id", "");
  if (id.empty()) { LOG(LogError) << "[MenuProvider] No id provided ! Menu skipped"; return; }
  if (mMenuDefinitions.contains(id)) { LOG(LogError) << "[MenuProvider] Menu '" << id << "' redefined ! Menu skipped"; return; }
  String caption = Xml::AttributeAsString(menu, "caption", "<NO TITLE>");
  if (caption.empty()) { LOG(LogError) << "[MenuProvider] No title provided for menu id: " << id; }
  bool animated = Xml::AttributeAsBool(menu, "animated", false);
  String help = Xml::AttributeAsString(menu, "help", "");
  String grayedHelp = Xml::AttributeAsString(menu, "grayedHelp", "");
  String condition = Xml::AttributeAsString(menu, "if", "");
  String icon = Xml::AttributeAsString(menu, "icon", "");

  std::vector<ItemDefinition> items;
  for (const XmlNode node: menu.children())
  {
    String name = node.name();
    // Deserialize inner submenu
    if (name == "menu") DeserializeMenu(node, &items);
    // Menu reference
    else if (name == "menuref") DeserializeMenuRef(id, items, node);
    // Item
    else if (name == "item") DeserializeItem(id, items, node);
  }

  mMenuDefinitions.insert(id, MenuDefinition(icon, caption, MenuDefinition::Footer::Recalbox, std::move(items),
                                             help, grayedHelp, condition, animated));
  if (parentItems != nullptr)
    parentItems->push_back(ItemDefinition(id, true));
}

void MenuProvider::DeserializeMenuRef(const String id, std::vector<ItemDefinition>& items, const XmlNode& menuRef)
{
  // Get & check attributes
  String ref = Xml::AttributeAsString(menuRef, "id", "");
  if (ref.empty()) { LOG(LogError) << "[MenuProvider] Menu reference missing or empty in parent menu " << id << ". Submenu skipped"; return; }

  // Store
  items.push_back(ItemDefinition(ref, true));
}

void MenuProvider::DeserializeItem(const String id, std::vector<ItemDefinition>& items, const XmlNode& item)
{
  // Get & check attributes
  String typeString = Xml::AttributeAsString(item, "id", "");
  if (id.empty()) { LOG(LogError) << "[MenuProvider] Item identifier missing or empty in parent menu " << id << ". Item skipped"; return; }
  MenuItemType type = DeserializeType(typeString);
  if (type == MenuItemType::_Error_) { LOG(LogError) << "[MenuProvider] Unknown Item identifier " << typeString << " in parent menu " << id << ". Item skipped"; return; }
  String caption = Xml::AttributeAsString(item, "caption", "<MISSING CAPTION>");
  if (caption.empty()) { LOG(LogError) << "[MenuProvider] Item missing caption in parent menu " << id << '.'; }
  String help = Xml::AttributeAsString(item, "help", "");
  String grayedHelp = Xml::AttributeAsString(item, "grayedHelp", "");
  String condition = Xml::AttributeAsString(item, "if", "");
  String icon = Xml::AttributeAsString(item, "icon", "");

  // Store
  items.push_back(ItemDefinition(type, icon, caption, help, grayedHelp, condition));
}

void MenuProvider::CheckMenuReferences()
{
  for(const auto& menu : mMenuDefinitions)
    for(const ItemDefinition& items : menu.second.mItems)
      if (items.mType == ItemDefinition::Type::SubMenu)
        if (!mMenuDefinitions.contains(items.mMenuId))
        { LOG(LogError) << "[MenuProvider] Unknown reference to menu '" << items.mMenuId << "' in menu captioned '" << menu.second.mCaption << '\''; }
}

void MenuProvider::BuildMenuIdentifiers()
{
  int identifier = 0;
  for(auto& menu : mMenuDefinitions)
  {
    mMenuIDIntToString[--identifier] = menu.first;
    mMenuIDStringToInt[menu.first] = identifier;
  }
}

void MenuProvider::BuildMenu(const String& identifier)
{
  MenuDefinition* menu = mMenuDefinitions.try_get(identifier);
  if (menu == nullptr) { LOG(LogError) << "[MenuProvider] Unknown menu identifier '" << identifier << '\''; return; }

  // Build menu GUI
  MenuBuilder* gui = new MenuBuilder(mWindow, *this, *menu);
  mWindow.pushGui(gui);
}

bool MenuProvider::EvaluateIdentifier(const String& identifier)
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

void MenuProvider::MenuBuilder::BuildMenuItems()
{
  for(const ItemDefinition& item : mDefinition.mItems)
  {
    // Add item
    switch (item.mType)
    {
      case ItemDefinition::Type::SubMenu:
      {
        // Get sub menu numeric id & definition
        int* intid = mProvider.mMenuIDStringToInt.try_get(item.mMenuId);
        if (intid == nullptr) { LOG(LogError) << "[MenuProvider] Unknown submenu identifier '" << item.mMenuId << "' in menu captioned " << mDefinition.mCaption; break; }
        MenuDefinition* menu = mProvider.mMenuDefinitions.try_get(item.mMenuId);
        if (menu == nullptr) { LOG(LogError) << "[MenuProvider] Unknown submenu identifier '" << item.mMenuId << "' in menu captioned " << mDefinition.mCaption; break; }
        // Condition?
        if (!menu->mCondition.empty() && !SimpleExpressionEvaluator(mProvider).Evaluate(menu->mCondition)) break;
        // Ok, create
        if (menu->mIcon != MenuThemeData::MenuIcons::Type::Unknown)
          AddSubMenu(menu->mCaption, menu->mIcon, *intid, &mProvider.mProcessor, menu->mHelp, mProvider.mProcessor.IsMenuUnselectable(item.mMenuId), menu->mUnselectableHelp);
        else
          AddSubMenu(menu->mCaption, *intid, &mProvider.mProcessor, menu->mHelp, mProvider.mProcessor.IsMenuUnselectable(item.mMenuId), menu->mUnselectableHelp);
        break;
      }
      case ItemDefinition::Type::Header:
      {
        // Condition?
        if (!item.mCondition.empty() && !SimpleExpressionEvaluator(mProvider).Evaluate(item.mCondition)) break;
        break;
      }
      case ItemDefinition::Type::Item: break;
      default:
      { LOG(LogError) << "[MenuProvider] Unknown menu item !"; }
    }
  }

  if (Count() == 0)
    AddText("EMPTY MENU", "CHECK MENU.XML!");
}

MenuItemType MenuProvider::DeserializeType(const String& type)
{
  static const HashMap<String, MenuItemType> sStringToItemType
    {
      { "RecalboxVersion", MenuItemType::RecalboxVersion },
      { "StorageDevice",   MenuItemType::StorageDevice },
      { "Language",        MenuItemType::Language },
      { "TimeZone",        MenuItemType::TimeZone },
      { "Keyboard",        MenuItemType::Keyboard },
    };
  if (MenuItemType* t = sStringToItemType.try_get(type); t != nullptr) return *t;
  return MenuItemType::_Error_;
}

