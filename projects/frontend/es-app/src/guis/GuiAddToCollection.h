//
// Created by pre5550-01 on 05/02/2026.
//

#include <components/ComponentList.h>
#include "components/ComponentGrid.h"
#include <components/NinePatchComponent.h>
#include <components/OptionListComponent.h>
#include <themes/MenuThemeData.h>
#include "systems/SystemManager.h"
#include <views/IAddToCollectionNotifier.h>

#include "games/SaveState.h"

class GuiAddToCollection : public Gui
{
    public:
        GuiAddToCollection(WindowManager& window, SystemManager& systemManager, FileData& game, IAddToCollectionNotifier* notifier, bool fromMenu);
    private:

    enum class Sort
    {
        Ascending,
        Descending,
      };

    SystemManager& mSystemManager;

    NinePatchComponent mBackground;
    ComponentGrid mGrid;
    const MenuThemeData& mMenuTheme;
    std::shared_ptr<TextComponent> mTitle;
    std::shared_ptr<TextComponent> mGameName;
    std::shared_ptr<ComponentList> mList;
    std::shared_ptr<ImageComponent> mThumbnail;
    std::vector<SaveState> mSaveStates;
    FileData& mGame;
    bool mIsLibretro;
    bool mFromMenu;
    SaveState mCurrentState;
    Sort mSort;
    IAddToCollectionNotifier* mInterface;

    bool ProcessInput(const InputCompactEvent& event) override;

    bool CollectHelpItems(Help& help) override;

    void onSizeChanged() override;

    void Update(int deltaTime) override;

    void Render(const Transform4x4f& parentTrans) override;

    void PopulateGrid();

    void updateInformations();

    void launch(int slot);

    void initGridsNStuff();

    void Delete();

    static bool asc(const SaveState& first, const SaveState& second)
    {
        if(first.GetIsAuto())
            return true;
        if(second.GetIsAuto())
            return false;

        return first.GetSlotNumber() < second.GetSlotNumber();
    }

    static bool desc(const SaveState& first, const SaveState& second)
    {
        if(first.GetIsAuto())
            return true;

        if(second.GetIsAuto())
            return false;

        return first.GetSlotNumber() > second.GetSlotNumber();
    }

    std::function<void()> func;
};
