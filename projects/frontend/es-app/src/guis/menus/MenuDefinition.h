//
// Created by bkg2k on 23/10/24.
//
#pragma once

#include "utils/String.h"
#include "themes/MenuThemeData.h"
#include "MenuItemType.h"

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
  bool mReboot;                                          //!< Must reboot on item change ?
  bool mRelaunch;                                        //!< Must relaunch on item change ?

  /*!
   * @brief Header constructor
   * @param caption header caption
   */
  ItemDefinition(const String& caption)
    : mType(Type::Header)
    , mItemType(MenuItemType::_Error_)
    , mCaption(caption)
    , mIcon(MenuThemeData::MenuIcons::Type::Unknown)
    , mReboot(false)
    , mRelaunch(false)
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
  ItemDefinition(const MenuItemType itemType, const String& icon, const String& caption, const String& help, const String& unselectableHelp, const String& condition, bool relaunch, bool reboot)
    : mType(Type::Item)
    , mItemType(itemType)
    , mCaption(caption)
    , mHelp(help)
    , mUnselectableHelp(unselectableHelp)
    , mCondition(condition)
    , mIcon(MenuThemeData::MenuIcons::IconFromString(icon))
    , mReboot(reboot)
    , mRelaunch(relaunch)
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
    , mReboot(false)
    , mRelaunch(false)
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

