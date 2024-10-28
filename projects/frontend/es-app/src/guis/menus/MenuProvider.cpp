//
// Created by bkg2k on 17/10/24.
//

#include "MenuProvider.h"
#include "RootFolders.h"
#include "Upgrade.h"
#include "hardware/devices/storage/StorageDevices.h"
#include "MenuBuilder.h"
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
  else { LOG(LogFatal) << "[MenuProvider] No menu definition in \"" << xmlPath; }

  // Post-processing
  CheckMenuReferences();
  BuildMenuIdentifiers();

  { LOG(LogInfo) << "[MenuProvider] " << mMenuDefinitions.size() << " menu definitions loaded."; }
}

void MenuProvider::DeserializeMenu(const XmlNode& menu, std::vector<ItemDefinition>* parentItems)
{
  String id = Xml::AttributeAsString(menu, "id", "");
  LOG(LogDebug) << "[MenuProvider] Deserialize menu " << id;
  if (id.empty()) { LOG(LogError) << "[MenuProvider] No id provided ! Menu skipped"; return; }
  if (mMenuDefinitions.contains(id)) { LOG(LogFatal) << "[MenuProvider] Menu '" << id << "' redefined ! Menu skipped"; }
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
    if (name == "menu")
      DeserializeMenu(node, &items);
    // Menu reference
    else if (name == "menuref") DeserializeMenuRef(id, items, node);
    // Item
    else if (name == "item") DeserializeItem(id, items, node);
    // Header
    else if (name == "header") DeserializeHeader(id, items, node);
    // Error
    else { LOG(LogFatal) << "[MenuProvider] Unknown menu node " << name; }
  }

  mMenuDefinitions.insert(id, MenuDefinition(icon, caption, MenuDefinition::Footer::Recalbox, std::move(items),
                                             help, grayedHelp, condition, animated));
  if (parentItems != nullptr)
    parentItems->push_back(ItemDefinition(id, true));
}

void MenuProvider::DeserializeMenuRef(const String& id, std::vector<ItemDefinition>& items, const XmlNode& menuRef)
{
  // Get & check attributes
  String ref = Xml::AttributeAsString(menuRef, "id", "");
  LOG(LogDebug) << "[MenuProvider] Deserialize menuref " << id;
  if (ref.empty()) { LOG(LogFatal) << "[MenuProvider] Menu reference missing or empty in parent menu " << id << ". Submenu skipped"; }

  // Store
  items.push_back(ItemDefinition(ref, true));
}

void MenuProvider::DeserializeItem(const String& id, std::vector<ItemDefinition>& items, const XmlNode& item)
{
  // Get & check attributes
  String typeString = Xml::AttributeAsString(item, "id", "");
  LOG(LogDebug) << "[MenuProvider] Deserialize item " << typeString;
  if (typeString.empty()) { LOG(LogFatal) << "[MenuProvider] Item identifier missing or empty in parent menu " << id << ". Item skipped"; }
  MenuItemType type = DeserializeType(typeString);
  if (type == MenuItemType::_Error_) { LOG(LogFatal) << "[MenuProvider] Unknown Item identifier " << typeString << " in parent menu " << id << ". Item skipped"; }
  String caption = Xml::AttributeAsString(item, "caption", "<MISSING CAPTION>");
  if (caption.empty()) { LOG(LogFatal) << "[MenuProvider] Item missing caption in parent menu " << id << '.'; }
  String help = Xml::AttributeAsString(item, "help", "");
  String grayedHelp = Xml::AttributeAsString(item, "grayedHelp", "");
  String condition = Xml::AttributeAsString(item, "if", "");
  String icon = Xml::AttributeAsString(item, "icon", "");
  bool relaunch = Xml::AttributeAsBool(item, "relaunch", false);
  bool reboot = Xml::AttributeAsBool(item, "reboot", false);

  // Store
  items.push_back(ItemDefinition(type, icon, caption, help, grayedHelp, condition, relaunch, reboot));
}

void MenuProvider::DeserializeHeader(const String& id, std::vector<ItemDefinition>& items, const XmlNode& header)
{
  String caption = Xml::AttributeAsString(header, "caption", "<MISSING CAPTION>");
  if (caption.empty()) { LOG(LogFatal) << "[MenuProvider] Item missing caption in parent menu " << id << '.'; }

  // Store
  items.push_back(ItemDefinition(caption));
}

void MenuProvider::CheckMenuReferences()
{
  for(const auto& menu : mMenuDefinitions)
    for(const ItemDefinition& items : menu.second.mItems)
      if (items.mType == ItemDefinition::Type::SubMenu)
        if (!mMenuDefinitions.contains(items.mMenuId))
        { LOG(LogFatal) << "[MenuProvider] Unknown reference to menu '" << items.mMenuId << "' in menu captioned '" << menu.second.mCaption << '\''; }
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
  MenuBuilder* gui = new MenuBuilder(mWindow, *this, mProcessor, *menu, mResolver);
  mWindow.pushGui(gui);
}

MenuItemType MenuProvider::DeserializeType(const String& type)
{
  static const HashMap<String, MenuItemType> sStringToItemType
  {
    { "RecalboxVersion",              MenuItemType::RecalboxVersion },
    { "UsedShare",                    MenuItemType::UsedShare },
    { "DeviceList",                   MenuItemType::DeviceList },
    { "StorageDevice",                MenuItemType::StorageDevice },
    { "Language",                     MenuItemType::Language },
    { "TimeZone",                     MenuItemType::TimeZone },
    { "Keyboard",                     MenuItemType::Keyboard },
    { "Shutdown",                     MenuItemType::Shutdown },
    { "FastShutdown",                 MenuItemType::FastShutdown },
    { "Restart",                      MenuItemType::Restart },
    { "RunKodi",                      MenuItemType::RunKodi },
    { "OpenLobby",                    MenuItemType::OpenLobby },
    { "EnableKodi",                   MenuItemType::EnableKodi },
    { "KodiResolution",               MenuItemType::KodiResolution },
    { "KodiOnStartup",                MenuItemType::KodiOnStartup },
    { "KodiOnX",                      MenuItemType::KodiOnX },
    { "CheckBios",                    MenuItemType::CheckBios },
    { "ShowLicense",                  MenuItemType::ShowLicense },
    { "ScrapeFrom",                   MenuItemType::ScrapeFrom },
    { "ScrapeAuto",                   MenuItemType::ScrapeAuto },
    { "ScrapeOptionNameFrom",         MenuItemType::ScrapeOptionNameFrom },
    { "ScrapeOptionImage",            MenuItemType::ScrapeOptionImage },
    { "ScrapeOptionVideo",            MenuItemType::ScrapeOptionVideo },
    { "ScrapeOptionThumb",            MenuItemType::ScrapeOptionThumb },
    { "ScrapeOptionRegionPriority",   MenuItemType::ScrapeOptionRegionPriority },
    { "ScrapeOptionRegionFavorite",   MenuItemType::ScrapeOptionRegionFavorite },
    { "ScrapeOptionLanguageFavorite", MenuItemType::ScrapeOptionLanguageFavorite },
    { "ScrapeOptionManual",           MenuItemType::ScrapeOptionManual },
    { "ScrapeOptionMap",              MenuItemType::ScrapeOptionMap },
    { "ScrapeOptionP2K",              MenuItemType::ScrapeOptionP2K },
    { "ScrapeOptionUsername",         MenuItemType::ScrapeOptionUsername },
    { "ScrapeOptionPassword",         MenuItemType::ScrapeOptionPassword },
    { "ScrapeFilter",                 MenuItemType::ScrapeFilter },
    { "ScrapeSystems",                MenuItemType::ScrapeSystems },
    { "ScrapeRun",                    MenuItemType::ScrapeRun },
  };
  if (MenuItemType* t = sStringToItemType.try_get(type); t != nullptr) return *t;
  { LOG(LogFatal) << "[MenuProvider] Unknown menu item ID " << type; }
  __builtin_unreachable();
}
