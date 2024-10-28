//
// Created by bkg2k on 17/10/24.
//
#pragma once

#include "MenuProcessor.h"
#include "MenuItemType.h"
#include "guis/menus/base/Menu.h"
#include "utils/eval/SimpleExpressionEvaluator.h"
#include "MenuDefinition.h"

// Formward declarations
class SystemData;

class MenuProvider : public StaticLifeCycleControler<MenuProvider>
{
  public:
    MenuProvider(WindowManager& window, SystemManager& systemManager, IGlobalVariableResolver& resolver)
      : StaticLifeCycleControler<MenuProvider>("menuprovider")
      , mProcessor(window, systemManager, *this)
      , mWindow(window)
      , mResolver(resolver)
    {
      DeserializeMenus();
    }

    /*!
     * @brief Build and show the given menu. Log & abort() if the menu does not exist
     * @param identifier Menu name, as defined in the xml file
     */
    static void ShowMenu(const String& identifier)
    {
      MenuProvider& This = Instance();
      This.mProcessor.ResetCurrentGame();
      This.BuildMenu(identifier);
    }

    /*!
     * @brief Build and show the given menu. Log & abort() if the menu does not exist
     * @param identifier Menu name, as defined in the xml file
     * @param system Displayed/selected system
     * @param game Displayed/selected game
     */
    static void ShowMenu(const String& identifier, SystemData& system, FileData& game)
    {
      MenuProvider& This = Instance();
      This.mProcessor.SetCurrentGame(system, game);
      This.BuildMenu(identifier);
    }

    /*!
     * @brief Build and show the given menu. Log & abort() if the menu does not exist
     * @param identifier Menu integer identifier
     * @param system Displayed/selected system
     * @param game Displayed/selected game
     */
    void ShowMenu(int identifier, SystemData& system, FileData& game)
    {
      mProcessor.SetCurrentGame(system, game);
      String* stringID = mMenuIDIntToString.try_get(identifier);
      if (stringID == nullptr) { LOG(LogError) << "[MenuProvider] Unknown menu integer identifier: " << identifier; return; }
      BuildMenu(*stringID);
    }

    MenuDefinition* SubmenuIntegerIDFromStringID(const String& menuID, [[out]] int& intID)
    {
      int* intid = mMenuIDStringToInt.try_get(menuID);
      if (intid == nullptr) { LOG(LogError) << "[MenuProvider] Unknown submenu identifier '" << menuID; return nullptr; }
      intID = *intid;
      MenuDefinition* menu = mMenuDefinitions.try_get(menuID);
      if (menu == nullptr) { LOG(LogError) << "[MenuProvider] Unknown submenu identifier '" << menuID; return nullptr; }
      return menu;
    }

  private:
    //! Menu processor
    MenuProcessor mProcessor;
    //! Window manager reference
    WindowManager& mWindow;
    //! Variable resolver reference
    IGlobalVariableResolver& mResolver;

    //! Menus definititons id:definition
    HashMap<String, MenuDefinition> mMenuDefinitions;
    //! Submenu numeric identifiers
    HashMap<int, String> mMenuIDIntToString;
    //! Submenu reverse numeric identifiers
    HashMap<String, int> mMenuIDStringToInt;

    /*!
     * @brief Deserialize menu.xml
     */
    void DeserializeMenus();

    /*!
     * @brief Deserialize single menu
     * @param menu Menu xml node
     * @param items Item list in which to add new deserialized submenu - null for top level menus menu
     */
    void DeserializeMenu(const XmlNode& menu, std::vector<ItemDefinition>* items);

    /*!
     * @brief Deserialize menu reference
     * @param id parent menu identifier
     * @param items Item list in which to add new deserialized reference
     * @param menuRef menu reference node
     */
    void DeserializeMenuRef(const String& id, std::vector<ItemDefinition>& items, const XmlNode& menuRef);

    /*!
     * @brief Deserialize single item
     * @param id parent menu identifier
     * @param items Item list in which to add new deserialized item
     * @param item Item xml node
     */
    void DeserializeItem(const String& id, std::vector<ItemDefinition>& items, const XmlNode& item);

    /*!
     * @brief Deserialize header
     * @param id parent menu identifier
     * @param items Item list in which to add new deserialized header
     * @param header Header xml node
     */
    void DeserializeHeader(const String& id, std::vector<ItemDefinition>& items, const XmlNode& header);

    /*!
     * @brief Deserialize item type
     * @param type Stringized type
     * @return Enum type
     */
    MenuItemType DeserializeType(const String& type);

    /*!
     * @brief Check all submenu reference and verify reference ID are existing menus
     */
    void CheckMenuReferences();

    /*!
     * @brief Build numeric menu identifier map
     */
    void BuildMenuIdentifiers();

    /*!
     * @brief Build & display a menu
     * @param identifier Menu identifier
     */
    void BuildMenu(const String& identifier);
};
