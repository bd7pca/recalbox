#include <systems/SystemManager.h>
#include "guis/menus/base/Menu.h"
#include "guis/GuiMetaDataEd.h"

class ISimpleGameListView;

class MenuGamelistOptions : public Menu
                          , private GuiMetaDataEd::IMetaDataAction
                          , private ISingleSelectorChanged<String::Unicode>
                          , private ISingleSelectorChanged<Regions::GameRegions>
                          , private ISingleSelectorChanged<FileSorts::Sorts>
                          , private IMultiSelectorChanged<RecalboxConf::GamelistDecoration>
                          , private ISubMenuSelected
                          , private ISwitchChanged
{
  public:
    /*!
     * @brief Constructor
     * @param window Main window
     * @param system Target system
     * @param systemManager System manager
     */
    MenuGamelistOptions(WindowManager&window, SystemData& system, SystemManager& systemManager, IArcadeGamelistInterface* arcadeInterface, const IGlobalVariableResolver& resolver);

    //! Build menu items
    void BuildMenuItems() final;

    //! Destructor
    ~MenuGamelistOptions() override;

  private:
    enum class Components
    {
      Download,
      JumpToLetter,
      Sorts,
      Regions,
      FlatFolders,
      FavoritesOnly,
      FavoritesFirst,
      MetaData,
      UpdateGamelist,
      Delete,
      DeleteScreeshot,
      SaveStates,
      MainMenu,
      Quit,
      Search,
      ArcadeOptions,
      AutorunGame,
      Decorations,
      SearchOtherVersions,
      SearchByLicence,
    };

    //! Global variable resolver
    const IGlobalVariableResolver& mResolver;
    //! System reference
    SystemData& mSystem;
    //! System manager reference
    SystemManager& mSystemManager;
    //! Gamelist UI reference
    ISimpleGameListView& mGamelist;
    //! Arcade interface
    IArcadeGamelistInterface* mArcade;
    //! Game submenu item
    ItemSubMenu* mGame;

    ItemSelector<FileSorts::Sorts>* mListSort;

    //! Refresh first menu entry
    void RefreshGameMenuContext();

    //! Get available letter List
    SelectorEntry<String::Unicode>::List GetLetterEntries();
    //! Get available sort List
    SelectorEntry<FileSorts::Sorts>::List GetSortEntries();
    //! Get available region List
    SelectorEntry<Regions::GameRegions>::List GetRegionEntries();
    //! Get gamelist decorations
    SelectorEntry<RecalboxConf::GamelistDecoration>::List GetDecorationEntries();
    /*
     * GuiMetaDataEd::IMetaDataAction implementation
     */

    void Delete(FileData& game) override;
    void Modified(ISimpleGameListView* gamelistview, FileData& game) override;

    /*
     * ISingleSelectorChanged<unsigned int> implementation
     */

    void MenuSingleChanged(const ItemSelectorBase<unsigned int>& item, int id, int index, const unsigned int& value) override;

    /*
     * ISingleSelectorChanged<FileSorts::Sorts> implementation
     */
    void MenuSingleChanged(const ItemSelectorBase<Regions::GameRegions>& item, int id, int index, const Regions::GameRegions& value) override;

    /*
     * ISingleSelectorChanged<FileSorts::Sorts> implementation
     */
    void MenuSingleChanged(const ItemSelectorBase<FileSorts::Sorts>& item, int id, int index, const FileSorts::Sorts& value) override;

    /*
     * ISingleSelectorChanged<RecalboxConf::GamelistDecoration> implementation
     */

    void MenuMultiChanged(const ItemSelectorBase<RecalboxConf::GamelistDecoration>& item, int id, int index, const std::vector<RecalboxConf::GamelistDecoration>& value) override;

    /*
     * ISubMenuSelected implementation
     */

    void SubMenuSelected(const ItemSubMenu& item, int id) override;

    /*
     * ISwitchChanged implementation
     */

    void MenuSwitchChanged(const ItemSwitch& item, bool& status, int id) override;
};
