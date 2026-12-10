/*******************************************************************************
Copyright (C) Altera Corporation
 
This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once
#include "IpUiControls.h"
#include "HapiVvpTmo.h"

class TmoROI
{
public:
    std::string ToString(bool csv);
    static TmoROI FromString(bool csvFormat, const std::string& strValue);
    void GetJSON(AtUtils::IJsonObjectPtr& spJsonObject);

    bool _enabled;
    bool _outside;
    bool _tmo_enabled;
    intel_vvp_tmo_roi _vvp_roi;
};

class TmoControls : public IpUiControls
{
    using RoiCustomControl = UiCustomControlWithValue<TmoROI>;

public:
    TmoControls(Hapi::VvpTmoPtr spTmo);
    std::vector<std::shared_ptr<UiControlContainer>> AddUiElements() override;
	std::string GetSettingsSectionName() override { return "ToneMapping"; }

private:
    void UpdateROI(bool updateUI = true);

    Hapi::VvpTmoPtr _spTmo;
	std::shared_ptr<UiControlContainer>     _spRoiEditorPanel;
	std::shared_ptr<UiControlContainer>     _spRoiSettingsPanel;
    std::shared_ptr<UiControlItemBoolean>   _spMainBypassControl;
    std::shared_ptr<UiControlItemBoolean>   _spWindowEnableControl;    
    std::shared_ptr<UiControlItemFloat>     _spXControl;
    std::shared_ptr<UiControlItemFloat>     _spYControl;
    std::shared_ptr<UiControlItemFloat>     _spWidthControl;
    std::shared_ptr<UiControlItemFloat>     _spHeightControl;
    std::shared_ptr<RoiCustomControl>       _spRoiCustomControl;

    std::shared_ptr<UiControlItemSlider>    _spMainLevelControl;
    std::shared_ptr<UiControlItemSlider>    _spWindowLevelControl;
    std::shared_ptr<UiControlItemSlider>    _spMainThresholdControl;
    std::shared_ptr<UiControlItemSlider>    _spWindowThresholdControl;
    TmoROI _roi = {};
    bool _ready = false;
    int32_t _roiEditorLeft = 0;
    int32_t _roiEditorWidth = 0;
    int32_t _roiEditorHeight = 0;
};

class ShowTmoRoiDialogUiUpdate : public UiUpdate
{
public:
    ShowTmoRoiDialogUiUpdate(const std::vector<std::shared_ptr<UiControlContainer>>& controls,
                             uint32_t clientID = allClients);
};
