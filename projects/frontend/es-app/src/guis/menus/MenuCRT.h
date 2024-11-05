//
// Created by digitalLumberjack on 20/0/2021.
//
// As part of the RECALBOX Project
// http://www.recalbox.com
//
#pragma once

#include <guis/menus/base/Menu.h>
#include "hardware/crt/CRTScanlines.h"

// Forward declaration
class SystemManager;

class MenuCRT : public Menu
              , private ISingleSelectorChanged<CrtAdapterType>
              , private ISingleSelectorChanged<String>
              , private ISingleSelectorChanged<CrtScanlines>
              , private ISingleSelectorChanged<ICrtInterface::HorizontalFrequency>
              , private ISliderChanged
              , private ISwitchChanged
              , private IActionTriggered
{
  public:
    /*!
     * @brief Default constructor
     * @param window Global window
     */
    explicit MenuCRT(WindowManager& window, SystemManager& systemManager, const String title);

    //! Default destructor
    ~MenuCRT() override;

    //! Build menu items
    void BuildMenuItems() final;

  private:
    enum class Components
    {
      CRTDac,
      EsResolution,
      GameRegion,
      GameResolution,
      DemoIn240pOn31kHz,
      ScanlinesOn31kHz,
      Extended15kHzRange,
      UseV2,
      SuperRez,
      ReduceLatency,
      RunAhead,
      ForceJack,
      Calibration,
      HorizontalPalOffset,
      VerticalPalOffset,
      ForceHDMI,
      JammaPanelButtons,
      JammaNeogeoLayoutP1,
      JammaNeogeoLayoutP2,
      JammaStartBtn1Credit,
      JammaHKOnStart,
      JammaExitOnStart,
      JammaMonoBoost,
      JammaScreenType,
      Jamma4Players,
      JammaAutoFire,
      JammaButtonsBtn6Gnd,
      JammaDualJoysticks,
      ResetJamma,
      JammaSoundOutput,
      JammaSoundOnStart,
      JammaDebounceTime
    };

    //! System manager reference
    SystemManager& mSystemManager;
    //! Dac selection
    ItemSelector<CrtAdapterType>* mDac;
    CrtAdapterType mOriginalDac;
    //! Es resolution
    ItemSelector<String>* mEsResolution;
    String mOriginalEsResolution;
    //! Force jack audio
    bool mForceJack;
    bool mOriginalForceJack;
    //! Force HDMI video
    bool mForceHDMI;
    bool mOriginalForceHDMI;
    bool mOriginalFrontendIn240pOn31kHz;
    std::string mOriginalJammaNeogeoLayout;
    ICrtInterface::HorizontalFrequency mOriginalResolution;
    ItemSelector<ICrtInterface::HorizontalFrequency>* mScreenTypeList;

    //! Get dacs
    static SelectorEntry<CrtAdapterType>::List GetDacEntries(bool onlyRgbDual);
    //! Get resolutions
    static SelectorEntry<String>::List GetEsResolutionEntries(bool only31kHz, bool supports120Hz, bool multisync, bool interlaced, [[out]] String& selectedValue);
    //! Get super resolutions
    static SelectorEntry<String>::List GetSuperRezEntries();
    //! Get scanlines
    static SelectorEntry<CrtScanlines>::List GetScanlinesEntries();


    /*!
     * @brief Get Horizontal frequency display test
     * @return Text
     */
    static String GetHorizontalFrequency();

    /*!
     * @brief Get 50hz display test
     * @return Texg
     */
    static String Get50hz();

    /*
     * IOptionListComponent<CrtAdapterType> implementation
     */

    void MenuSingleChanged(const ItemSelectorBase<CrtAdapterType>& item, int id, int index, const CrtAdapterType& value) final;

    /*
     * IOptionListComponent<std::string> implementation
     */

    void MenuSingleChanged(const ItemSelectorBase<String>& item, int id, int index, const String& value) final;

    /*
     * IOptionListComponent<CrtScanlines> implementation
     */
    void MenuSingleChanged(const ItemSelectorBase<CrtScanlines>& item, int id, int index, const CrtScanlines& value) final;

    /*
     * IOptionListComponent<ICrtInterface::HorizontalFrequency> implementation
     */
    void MenuSingleChanged(const ItemSelectorBase<ICrtInterface::HorizontalFrequency>& item, int id, int index, const ICrtInterface::HorizontalFrequency& value) final;

    /*
     * ISwitchChanged implementation
     */
    void MenuSwitchChanged(const ItemSwitch& item, bool& status, int id) final;

    /*
     * ISliderChanged implementation
     */
    void MenuSliderMoved(int id, float value) final;

    /*
     * IActionTriggered implementation
     */

    void MenuActionTriggered(ItemAction& item, int id) final;
};
