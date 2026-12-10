/*******************************************************************************
Copyright (C) Altera Corporation
 
This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "TmoControls.h"

static const uint32_t panelWidth = 370;
static constexpr bool    factorySettingBypass = false;
static constexpr int32_t factorySettingThreshold = 5000;
static constexpr int32_t factorySettingLevel = 60;

TmoControls::TmoControls(Hapi::VvpTmoPtr spTmo)
:   _spTmo(spTmo)
,   _roiEditorLeft{panelWidth + 13}
,   _roiEditorWidth(1300)
,   _roiEditorHeight(785)
{
}

std::vector<std::shared_ptr<UiControlContainer>> TmoControls::AddUiElements()
{
    if (!_spTmo)
        return {};

    auto spContainer = std::make_shared<UiControlContainer>("Tone Mapping", GetSettingsSectionName());
    intel_vvp_tmo_instance* pInstance = _spTmo->GetInstance();

    auto mainBypassCB = [=, this](uint32_t clientID, bool& value) 
    { 
        _roi._tmo_enabled = !value;
        intel_vvp_tmo_set_bypass(pInstance, value ? 1 : 0); 
        if (_spWindowEnableControl)
            _spWindowEnableControl->UpdateValue(value);

        // Switch the ROI editor colors
        if (_spRoiCustomControl)
            _spRoiCustomControl->UpdateValue(_roi);
    };
    _spMainBypassControl = spContainer->AddBoolControl("Bypass", mainBypassCB, "BypassTMO", factorySettingBypass);

    auto mainThresholdCB = [=, this](uint32_t clientID, int32_t& value) 
    {
        intel_vvp_tmo_set_threshold(pInstance, static_cast<uint32_t>(value));
        if (_spWindowThresholdControl)
            _spWindowThresholdControl->UpdateValue(value);
    };
    _spMainThresholdControl = spContainer->AddSliderControl("Threshold", 0, 9000, mainThresholdCB, "TmoThreshold", factorySettingThreshold);

    auto mainLevelCB = [=, this](uint32_t clientID, int32_t& value) 
    { 
        intel_vvp_tmo_set_volume(pInstance, static_cast<uint32_t>(value)); 
        if (_spWindowLevelControl)
            _spWindowLevelControl->UpdateValue(value);
    };
    _spMainLevelControl = spContainer->AddSliderControl("Level", 0, 100, mainLevelCB, "TmoLevel", factorySettingLevel);

    auto showRoiCB = [this](uint32_t clientID) { ShowTmoRoiDialogUiUpdate({ _spRoiSettingsPanel, _spRoiEditorPanel }, clientID); };
    spContainer->AddButtonControl("Edit ROI", showRoiCB);

	_spRoiSettingsPanel = std::make_shared<UiControlContainer>("Controls", "TmoRoi");

    auto windowBypassCB = [=, this](uint32_t clientID, bool& value) 
    { 
        _roi._tmo_enabled = !value;
        intel_vvp_tmo_set_bypass(pInstance, value ? 1 : 0); 
        if (_spMainBypassControl)
            _spMainBypassControl->UpdateValue(value);

        // Switch the ROI editor colors
        if (_spRoiCustomControl)
            _spRoiCustomControl->UpdateValue(_roi);
    };
    _spWindowEnableControl = _spRoiSettingsPanel->AddBoolControl("Enable TMO", windowBypassCB, "EnableTMO", factorySettingBypass);

    auto windowThresholdCB = [=, this](uint32_t clientID, int32_t& value) 
    {
        intel_vvp_tmo_set_threshold(pInstance, static_cast<uint32_t>(value));
        if (_spMainThresholdControl)
            _spMainThresholdControl->UpdateValue(value);
    };
    _spWindowThresholdControl = _spRoiSettingsPanel->AddSliderControl("Threshold", 0, 9000, windowThresholdCB, "TmoThreshold", factorySettingThreshold);

    auto windowLevelCB = [=, this](uint32_t clientID, int32_t& value) 
    { 
        intel_vvp_tmo_set_volume(pInstance, static_cast<uint32_t>(value)); 
        if (_spMainLevelControl)
            _spMainLevelControl->UpdateValue(value);
    };
    _spWindowLevelControl = _spRoiSettingsPanel->AddSliderControl("Level", 0, 100, windowLevelCB, "TmoLevel", factorySettingLevel);

    _spRoiSettingsPanel->AddSeparator();

    auto enableRoiCB = [this](uint32_t clientId, bool& value)
    {
        _roi._enabled = value;
        intel_vvp_tmo_enable_region_of_interest(_spTmo->GetInstance(), value);

        // Show/hide the ROI editor
        if (_spRoiCustomControl)
            _spRoiCustomControl->UpdateValue(_roi);
    };
    _spRoiSettingsPanel->AddBoolControl("Enable ROI", enableRoiCB, "roiEnable", false);
	auto roiOutsideCB = [this](uint32_t clientId, bool& value) 
    {  
        _roi._outside = value;
        intel_vvp_tmo_set_region_of_interest_outside(_spTmo->GetInstance(), value);

        // Switch the ROI editor colors
        if (_spRoiCustomControl)
            _spRoiCustomControl->UpdateValue(_roi);
    };
    _spRoiSettingsPanel->AddBoolControl("ROI Outside", roiOutsideCB, "roiOutside", false);
    
    auto xCB = [this](uint32_t clientId, float& value) { _roi._vvp_roi._x = value; UpdateROI(); };
    _spXControl = _spRoiSettingsPanel->AddFloatControl("X", 0.0f, 0.875, xCB, "roiX", 0.125f);
    auto yCB = [this](uint32_t clientId, float& value) { _roi._vvp_roi._y = value; UpdateROI(); };
    _spYControl = _spRoiSettingsPanel->AddFloatControl("Y", 0.0f, 0.7778f, yCB, "roiY", 0.2222f );
    auto widthCB = [this](uint32_t clientId, float& value) { _roi._vvp_roi._width = value; UpdateROI(); };
    _spWidthControl = _spRoiSettingsPanel->AddFloatControl("Width", 0.125f, 1.0f, widthCB, "roiWidth", 0.75f);
    auto heightCB = [this](uint32_t clientId, float& value) { _roi._vvp_roi._height = value; UpdateROI(); };
    _spHeightControl = _spRoiSettingsPanel->AddFloatControl("Height", 0.2222f, 1.0f, heightCB, "roiHeight", 0.5555f);

    _spRoiSettingsPanel->AddSeparator();

    _spRoiSettingsPanel->AddLabelControl("Presets");
    int32_t margin = 12;

    auto leftHalfCB = [this](uint32_t clientID) { _roi._vvp_roi._x = 0.0f; _roi._vvp_roi._y = 0.0f; _roi._vvp_roi._width = 0.5f; _roi._vvp_roi._height = 1.0f; UpdateROI(); };
    _spRoiSettingsPanel->AddButtonControl("Left half", leftHalfCB)->AddAttributes({{ "center", "true" }});
    auto rightHalfCB = [this](uint32_t clientID) { _roi._vvp_roi._x = 0.5f; _roi._vvp_roi._y = 0.0f; _roi._vvp_roi._width = 0.5f; _roi._vvp_roi._height = 1.0f; UpdateROI(); };
    _spRoiSettingsPanel->AddButtonControl("Right half", rightHalfCB)->AddAttributes({{ "center", "true" }});
    auto topHalfCB = [this](uint32_t clientID) { _roi._vvp_roi._x = 0.0f; _roi._vvp_roi._y = 0.0f; _roi._vvp_roi._width = 1.0f; _roi._vvp_roi._height = 0.5f; UpdateROI(); };
    _spRoiSettingsPanel->AddButtonControl("Top half", topHalfCB)->AddAttributes({{ "center", "true" }});
    auto bottomHalfCB = [this](uint32_t clientID) { _roi._vvp_roi._x = 0.0f; _roi._vvp_roi._y = 0.5f; _roi._vvp_roi._width = 1.0f; _roi._vvp_roi._height = 0.5f; UpdateROI(); };
    _spRoiSettingsPanel->AddButtonControl("Bottom half", bottomHalfCB)->AddAttributes({{ "center", "true" }});
    auto centerCB = [this](uint32_t clientID) { _roi._vvp_roi._x = 0.25f; _roi._vvp_roi._y = 0.25f; _roi._vvp_roi._width = 0.5f; _roi._vvp_roi._height = 0.5f; UpdateROI(); };
    _spRoiSettingsPanel->AddButtonControl("Center", centerCB)->AddAttributes({{ "center", "true" }});

    _spRoiSettingsPanel->SetLeftAnchor({ ANCHOR_TYPE::PARENT_NEAR, margin });
    _spRoiSettingsPanel->SetTopAnchor({ ANCHOR_TYPE::PARENT_NEAR, margin });
    _spRoiSettingsPanel->SetRightAnchor({ ANCHOR_TYPE::FIXED_SIZE, panelWidth });
    _spRoiSettingsPanel->SetBottomAnchor({ ANCHOR_TYPE::FIXED_SIZE, 0 });

	_spRoiEditorPanel = std::make_shared<UiControlContainer>("Region Editor", "TmoRoiEditor");
    _spRoiEditorPanel->SetLeftAnchor({ ANCHOR_TYPE::PARENT_NEAR, _roiEditorLeft + margin });
    _spRoiEditorPanel->SetTopAnchor({ ANCHOR_TYPE::PARENT_NEAR, margin });
    _spRoiEditorPanel->SetRightAnchor({ ANCHOR_TYPE::FIXED_SIZE, _roiEditorWidth });
    _spRoiEditorPanel->SetBottomAnchor({ ANCHOR_TYPE::FIXED_SIZE, _roiEditorHeight });

    auto roiUpdateCB = [this](uint32_t clientId, TmoROI& value) 
    { 
        // Only copy the intel_vvp_tmo_roi parts
        _roi._vvp_roi = value._vvp_roi;
        UpdateROI(true); 
    };
    _spRoiCustomControl = std::make_shared<RoiCustomControl>("OJRoiControl", _roi, roiUpdateCB);
    _spRoiEditorPanel->Add(_spRoiCustomControl);

    _ready = true;
    UpdateROI(false);

    // Save these control panels, so they can be added to the dialog box,
    // and they get loaded with settings
    _dialogControls = { _spRoiSettingsPanel, _spRoiEditorPanel };

    return {spContainer};
}

void TmoControls::UpdateROI(bool updateUI)
{
    if (_ready)
    {
        // Push the validated _roi to the driver
        if (_roi._vvp_roi._x < 0.0f)
            _roi._vvp_roi._x = 0.0f;
        if (_roi._vvp_roi._x > 1.0f)
            _roi._vvp_roi._x = 1.0f;
        if (_roi._vvp_roi._y < 0.0f)
            _roi._vvp_roi._y = 0.0f;
        if (_roi._vvp_roi._y > 1.0f)
            _roi._vvp_roi._y = 1.0f;
        if (_roi._vvp_roi._width < 0.0f)
            _roi._vvp_roi._width = 0.0f;
        if (_roi._vvp_roi._height < 0.0f)
            _roi._vvp_roi._height = 0.0f;
        if (_roi._vvp_roi._x + _roi._vvp_roi._width > 1.0f)
            _roi._vvp_roi._width = 1.0f - _roi._vvp_roi._x;
        if (_roi._vvp_roi._y + _roi._vvp_roi._height > 1.0f)
            _roi._vvp_roi._height = 1.0f - _roi._vvp_roi._y;

        if (updateUI)
        {
            _spXControl->UpdateValue(_roi._vvp_roi._x);
            _spYControl->UpdateValue(_roi._vvp_roi._y);
            _spWidthControl->UpdateValue(_roi._vvp_roi._width);
            _spHeightControl->UpdateValue(_roi._vvp_roi._height);
            _spRoiCustomControl->UpdateValue(_roi);
        }

        intel_vvp_tmo_set_region_of_interest(_spTmo->GetInstance(), _roi._vvp_roi);
    }
}

///////////////////////////////////////////////////////////////////////////////

std::string TmoROI::ToString(bool csvFormat)
{
    if (csvFormat)
    {
		std::string stringValue = AtUtils::FormatString("%f,%f,%f,%f,%s,%s", _vvp_roi._x, _vvp_roi._y, 
                                                        _vvp_roi._width, _vvp_roi._height,
                                                        _enabled ? "true" : "false",
                                                        _outside ? "true" : "false",
                                                        _tmo_enabled ? "true" : "false");
		return stringValue;
    }
    else
    {
        auto spJson = AtUtils::IJson::Create();
        if (!spJson)
            return {};

        auto spObject = spJson->RootObject();
        if (!spObject)
            return {};

        spObject->AddValue("x", _vvp_roi._x);
        spObject->AddValue("y", _vvp_roi._y);
        spObject->AddValue("width", _vvp_roi._width);
        spObject->AddValue("height", _vvp_roi._height);
        spObject->AddValue("enabled", _enabled);
        spObject->AddValue("outside", _outside);
        spObject->AddValue("tmo_enabled", _tmo_enabled);
        return spJson->ToString();
    }    
}

void TmoROI::GetJSON(AtUtils::IJsonObjectPtr& spJsonObject)
{
    spJsonObject->AddValue("x", _vvp_roi._x);
    spJsonObject->AddValue("y", _vvp_roi._y);
    spJsonObject->AddValue("width", _vvp_roi._width);
    spJsonObject->AddValue("height", _vvp_roi._height);
    spJsonObject->AddValue("enabled", _enabled);
    spJsonObject->AddValue("outside", _outside);
    spJsonObject->AddValue("tmo_enabled", _tmo_enabled);
}

TmoROI TmoROI::FromString(bool csvFormat, const std::string& strValue)
{
    TmoROI value{0};

    if (csvFormat)
    {
        std::string stringValue(strValue);
        std::string xString = UiElement::CsvExtract(stringValue);
        std::string yString = UiElement::CsvExtract(stringValue);
        std::string widthString = UiElement::CsvExtract(stringValue);
        std::string heightString = UiElement::CsvExtract(stringValue);
        std::string enabledString = UiElement::CsvExtract(stringValue);
        std::string outsideString = UiElement::CsvExtract(stringValue);
        std::string tmoEnabledString = UiElement::CsvExtract(stringValue);

        value._vvp_roi._x = AtUtils::FromString<float>(xString);
        value._vvp_roi._y = AtUtils::FromString<float>(yString);
        value._vvp_roi._width = AtUtils::FromString<float>(widthString);
        value._vvp_roi._height = AtUtils::FromString<float>(heightString);
        value._enabled = AtUtils::FromString<bool>(enabledString);
        value._outside = AtUtils::FromString<bool>(outsideString);
        value._tmo_enabled = AtUtils::FromString<bool>(tmoEnabledString);
    }
    else
    {
        auto spJson = AtUtils::IJson::Create(strValue);
        if (!spJson)
            return {};

        auto spObject = spJson->Parse();
        if (!spObject)
            return {};

        value._vvp_roi._x = static_cast<float>(spObject->GetValue<double>("x"));
        value._vvp_roi._y = static_cast<float>(spObject->GetValue<double>("y"));
        value._vvp_roi._width = static_cast<float>(spObject->GetValue<double>("width"));
        value._vvp_roi._height = static_cast<float>(spObject->GetValue<double>("height"));
        value._enabled = spObject->GetValue<bool>("enabled");
        value._outside = spObject->GetValue<bool>("outside");
        value._tmo_enabled = spObject->GetValue<bool>("tmo_enabled");
    } 

    return value;
}

///////////////////////////////////////////////////////////////////////////////

ShowTmoRoiDialogUiUpdate::ShowTmoRoiDialogUiUpdate(const std::vector<std::shared_ptr<UiControlContainer>>& controls,
                                                   uint32_t clientID)
:   UiUpdate(clientID)
{
    UiUpdateJSON document;
    AtUtils::IJsonObjectPtr spNode = document.GetRoot();
    AtUtils::IJsonObjectPtr spCommandNode = spNode->AddObject("ModalDialog");
    spCommandNode->AddValue("dialog_type", "TmoRoiDialog");
    spCommandNode->AddValue("dialog_title", "Tone Mapping Region of Interest");

    auto spControlsArray = spCommandNode->AddArray("Controls");

    for (const auto& spControl : controls)
    {
        auto spJsonObject = spControlsArray->AddElement()->AddObject();
        spControl->GetJSON(spJsonObject);
    }

    _jsonString = document.ToString();
    Notify();
}

