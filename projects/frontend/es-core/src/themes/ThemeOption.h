//
// Created by bkg2k on 26/06/25.
//
#pragma once

#include <algorithm>
#include "utils/locale/LocaleHelper.h"
#include <utils/String.h>
#include <utils/storage/HashMap.h>
#include <utils/storage/Set.h>
#include <utils/os/system/Mutex.h>

struct ThemeOption
{
  public:
    /*!
     * @brief Constructor
     * @param name Subset raw name
     */
    explicit ThemeOption(const String& name)  : mRawName(name) { Mutex::AutoLock locker(sGlobalGuardian); mIndex = ++sGlobalIndex; }

    /*!
     * @brief Set user-friendly name
     * @param displayableName Name used in menus
     */
    ThemeOption& SetUserFriendlyName(const String& displayableName) { mUserFriendlyName = displayableName; return *this; }

    /*!
     * @brief Set user-friendly help message
     * @param help Help use din menus
     */
    ThemeOption& SetUserFriendlyHelp(const String& help) { mHelp = help; return *this; }

    /*!
     * @brief Add a value to the option value list
     * @param value Value to add
     */
    ThemeOption& AddValue(const String& value) { mValues.insert(value); return *this; }

    //! Available?
    [[nodiscard]] bool IsValid() const { return !mValues.empty(); }

    //! Finalize & validate
    ThemeOption& Finalize()
    {
      // Special option for gameclips

      if (!mValues.empty() && mRawName == "gameclipview") mValues.insert("0 - DEFAULT");

      // Auto-translate old-default theme options
      if (mRawName == "colorset"    ) { SetUserFriendlyName(_("THEME'S COLORSET"));            SetUserFriendlyHelp(_("Select a colorset from this theme.")); }
      if (mRawName == "iconset"     ) { SetUserFriendlyName(_("THEME'S ICONSET"));             SetUserFriendlyHelp(_("Select an iconset from this theme.")); }
      if (mRawName == "menu"        ) { SetUserFriendlyName(_("THEME'S MENU STYLE"));          SetUserFriendlyHelp(_("Select menu style from this theme.")); }
      if (mRawName == "systemview"  ) { SetUserFriendlyName(_("THEME'S SYSTEMVIEW LAYOUT"));   SetUserFriendlyHelp(_("Select system view layout from this theme.")); }
      if (mRawName == "gamelistview") { SetUserFriendlyName(_("THEME'S GAMELISTVIEW LAYOUT")); SetUserFriendlyHelp(_("Select gamelist view layout from this theme.")); }
      if (mRawName == "gameclipview") { SetUserFriendlyName(_("THEME'S GAMECLIPVIEW LAYOUT")); SetUserFriendlyHelp(_("Select gameclip view layout from this theme.")); }

      return *this;
    }

    //! Index
    [[nodiscard]] int Index() const { return mIndex; }

    //! Get name
    [[nodiscard]] const String& Name() const { return mRawName; }
    //! Get translated name
    [[nodiscard]] const String& DisplayName() const { return mUserFriendlyName.empty() ? mRawName : mUserFriendlyName; }
    //! Get translated help
    [[nodiscard]] const String& Help() const { return mHelp; }
    //! Get value list
    [[nodiscard]] const HashSet<String>& Values() const { return mValues; }
    //! Get value list as vector
    //! Get value list
    [[nodiscard]] String::List SortedValue() const
    {
      String::List result;

      // Get raw list
      for(const String& value : Values()) result.push_back(value);
      // Try numeric sorting, else  use an alphanumeric sort
      if (!TrySortNumerically(result)) std::ranges::sort(result);

      return result;
    }

  private:
    //! Increasing index
    static int sGlobalIndex;
    //! Global index protector
    static Mutex sGlobalGuardian;

    //! Subset name
    String mRawName;
    //! Translated name for menu & other display
    String mUserFriendlyName;
    //! Help string
    String mHelp;
    //! Value list
    HashSet<String> mValues;
    //! Index
    int mIndex;

    static bool TrySortNumerically(String::List& list)
    {
      HashMap<String, int> nameToNumeric;
      for(const String& item : list)
      {
        if (item.empty()) return false;
        size_t pos = item.find_first_not_of("0123456789");
        if (pos == 0) return false;
        nameToNumeric[item] = (pos == std::string::npos) ? item.AsInt() : item.AsInt(item[pos]);
      }

      std::ranges::sort(list, [&nameToNumeric] (const String& a, const String& b) -> bool { return nameToNumeric[a] < nameToNumeric[b]; });
      return true;
    }
};