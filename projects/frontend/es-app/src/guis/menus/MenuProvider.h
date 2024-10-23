//
// Created by bkg2k on 17/10/24.
//
#pragma once

#include "MenuProcessor.h"
#include "MenuItemType.h"
#include "guis/menus/base/Menu.h"
#include "utils/eval/SimpleExpressionEvaluator.h"

// Formward declarations
class SystemData;

class MenuProvider : public StaticLifeCycleControler<MenuProvider>
                   , public SimpleExpressionEvaluator::IIdentifierEvaluator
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
    void ShowMenu(const String& identifier)
    {
      mProcessor.ResetCurrentGame();
      BuildMenu(identifier);
    }

    /*!
     * @brief Build and show the given menu. Log & abort() if the menu does not exist
     * @param identifier Menu name, as defined in the xml file
     * @param system Displayed/selected system
     * @param game Displayed/selected game
     */
    void ShowMenu(const String& identifier, SystemData& system, FileData& game)
    {
      mProcessor.SetCurrentGame(system, game);
      BuildMenu(identifier);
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

  private:
    // Single item definition
    struct ItemDefinition
    {
      const enum class Type { Item, SubMenu, Header } mType; //!< Type
      const MenuItemType mItemType;                          //!< Item type
      const String mCaption;                                 //!< Item/SubMenu/Header caption
      const String mHelp;                                    //!< Item/SubMenu regular help
      const String mUnselectableHelp;                        //!< Item/SubMenu unselectable help
      const String mMenuId;                                  //!< Submenu identifier
      const String mCondition;                               //!< Dynamic condition
      MenuThemeData::MenuIcons::Type mIcon;                  //!< Icon

      /*!
       * @brief Header constructor
       * @param caption header caption
       */
      ItemDefinition(const String& caption)
        : mType(Type::Header)
        , mItemType(MenuItemType::_Error_)
        , mCaption(caption)
        , mIcon(MenuThemeData::MenuIcons::Type::Unknown)
      {}

      /*!
       * @brief Item constructor
       * @param itemType Item type
       * @param icon Icon name - empty for no icon
       * @param caption Item caption
       * @param help Regular help string
       * @param unselectableHelp Help string when the item is grayed
       * @param condition Dynamic condition for the item to appear in the menu
       */
      ItemDefinition(const MenuItemType itemType, const String& icon, const String& caption, const String& help, const String& unselectableHelp, const String& condition)
        : mType(Type::Item)
        , mItemType(itemType)
        , mCaption(caption)
        , mHelp(help)
        , mUnselectableHelp(unselectableHelp)
        , mCondition(condition)
        , mIcon(MenuThemeData::MenuIcons::IconFromString(icon))
      {}

      /*!
       * @brief Submenu constructor
       * @param menuId Menuy identifier
       * @param icon Icon name- empty fo rno icon
       * @param caption Menu caption
       * @param help Regular help string
       * @param unselectableHelp Help string when the item is grayed
       * @param condition Dynamic condition for the submenu to appear in the menu
       */
      ItemDefinition(const String& menuId, bool)
        : mType(Type::SubMenu)
        , mItemType(MenuItemType::_Error_)
        , mMenuId(menuId)
        , mIcon(MenuThemeData::MenuIcons::Type::Unknown)
      {}
    };

    // Single menu structure
    struct MenuDefinition
    {
      const std::vector<ItemDefinition> mItems;           //!< Item definitions
      const String mCaption;                              //!< Menu caption
      const String mHelp;                                 //!< Item/SubMenu regular help
      const String mUnselectableHelp;                     //!< Item/SubMenu unselectable help
      const String mCondition;                            //!< Dynamic condition
      const enum class Footer { Recalbox, Game } mFooter; //!< Footer type
      MenuThemeData::MenuIcons::Type mIcon;               //!< Icon
      const bool mAnimated;                               //!< Menu animation ?

      MenuDefinition(const String& icon, const String& caption, Footer footer, std::vector<ItemDefinition>&& items,
                     const String& help, const String& unselectableHelp, const String& condition, bool animated)
        : mItems(items)
        , mCaption(caption)
        , mHelp(help)
        , mUnselectableHelp(unselectableHelp)
        , mCondition(condition)
        , mFooter(footer)
        , mIcon(MenuThemeData::MenuIcons::IconFromString(icon))
        , mAnimated(animated)
      {}
    };

    class MenuBuilder : public Menu
    {
      public:
        /*!
         * @brief Constructor
         * @param definition Menu definition
         * @param menuProcessor Menu event processor
         */
        MenuBuilder(WindowManager& window, MenuProvider& provider, const MenuDefinition& definition)
          : Menu(window, definition.mCaption, String::Empty, definition.mAnimated)
          , mProvider(provider)
          , mDefinition(definition)
        {}

        /*!
         * @brief Inherited classes must add items in here
         */
        void BuildMenuItems() final;

      private:
        //! Provider
        MenuProvider& mProvider;

        const MenuDefinition& mDefinition;    //!< Definition
    };

    // Give builder full access
    friend class MenuBuilder;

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
    void DeserializeMenuRef(const String id, std::vector<ItemDefinition>& items, const XmlNode& menuRef);

    /*!
     * @brief Deserialize single item
     * @param id parent menu identifier
     * @param items Item list in which to add new deserialized item
     * @param item Item xml node
     */
    void DeserializeItem(const String id, std::vector<ItemDefinition>& items, const XmlNode& item);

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

    /*
     * SimpleExpressionEvaluator::IIdentifierEvaluator
     */

    /*!
     * @brief Must return a boolean evaluation of the given identifier
     * @param identifier String identifier to evaluate
     * @return True or false depending of the identifier evaluation
     */
    bool EvaluateIdentifier(const String& identifier) final;
};
