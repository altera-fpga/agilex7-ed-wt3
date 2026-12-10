/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Wt3UiControls.h"
#include "AppToolkitStringUtils.h"
#include "HdmiTimings.h"

#ifdef DEBUG
#define WARP_OUTPUT_CONTROL
#endif /* DEBUG*/

static constexpr uint32_t panelWidth = 370;

Wt3UiControls::Wt3UiControls(std::shared_ptr<Wt3Pipeline> wt3Pipeline,
                             bool warpDialog)
:   _wt3Pipeline{wt3Pipeline}
,   _warpDialog{warpDialog}
,   _enableDebugControls{false}
{
}

std::vector<std::shared_ptr<UiControlContainer>> Wt3UiControls::AddUiElements()
{
    bool easyWarp = (_wt3Pipeline->GetWarpAdapter() && _wt3Pipeline->GetWarpAdapter()->IsEasyWarp());

    // HDMI Input
    auto hdmiInputContainer = std::make_shared<UiControlContainer>("HDMI Input", GetSettingsSectionName());

    _inputResolution = hdmiInputContainer->AddLabelControl("Resolution", "-");
    _inputRate = hdmiInputContainer->AddLabelControl("Frame rate", "-");
    _inputColourSpace = hdmiInputContainer->AddLabelControl("Color space", "-");
    _inputBitDepth = hdmiInputContainer->AddLabelControl("Bit depth", "-");


    // Mixer
    std::shared_ptr<UiControlContainer> mixerContainer;

    static constexpr std::string mixer_control_title{
#ifdef PIPELINE_MIXER_CONTROL
        "Mixer"
#else
        "Logo"
#endif /* */
    };

    mixerContainer = std::make_shared<UiControlContainer>(mixer_control_title, GetSettingsSectionName());

#ifdef PIPELINE_MIXER_CONTROL
    auto mixerPipeInputCb = [this](uint32_t clientId, bool& value) { _wt3Pipeline->EnableMixerInput(Wt3Pipeline::MixerInput::Warp, value); };
    mixerContainer->AddBoolControl("warp", mixerPipeInputCb, "mixerPipeInput", true);
    auto videoOpacityCB = [this](uint32_t clientId, float& value) { _wt3Pipeline->SetMixerInputOpacity(Wt3Pipeline::MixerInput::Warp, value); };
    mixerContainer->AddSliderControl("Opacity",  0.0f, 100.0f, videoOpacityCB, "videoOpacity", 100.0f, 1);

    mixerContainer->AddSeparator();
#endif /* PIPELINE_MIXER_CONTROL */    

    auto mixerFbInputCb = [this](uint32_t clientId, bool& value) { _wt3Pipeline->EnableMixerInput(Wt3Pipeline::MixerInput::Icon, value); };
    mixerContainer->AddBoolControl("Logo", mixerFbInputCb, "mixerLogoInput", true);
    auto logoOpacityCB = [this](uint32_t clientId, float& value) { _wt3Pipeline->SetMixerInputOpacity(Wt3Pipeline::MixerInput::Icon, value); };
    mixerContainer->AddSliderControl("Opacity", 0.0f, 100.0f, logoOpacityCB, "logoOpacity", 70.0f, 1);

#ifdef WARP_OUTPUT_CONTROL    
    // Warp output
    std::shared_ptr<UiControlContainer> warpOutputContainer;

    bool showWarpOutput = true;

    if(!easyWarp && showWarpOutput)
    {
        warpOutputContainer = std::make_shared<UiControlContainer>("Warp Output", GetSettingsSectionName());

        std::vector<UiEnumOption> resolutionOptions = 
        {
            { "Follow HDMI Input", (uint32_t)WarpOutputSetting::FOLLOW_HDMI_INPUT },
            { "Follow HDMI Output", (uint32_t)WarpOutputSetting::FOLLOW_HDMI_OUTPUT },
            { "1024x576", (uint32_t)WarpOutputSetting::W1024x576 },
            { "1280x720", (uint32_t)WarpOutputSetting::W1280x720 },
            { "1440x900", (uint32_t)WarpOutputSetting::W1440x900 },
            { "1440x904", (uint32_t)WarpOutputSetting::W1440x904 },
            { "1920x1080", (uint32_t)WarpOutputSetting::W1920x1080 },
            { "2048x1080", (uint32_t)WarpOutputSetting::W2048x1080 },
            { "1600x1200", (uint32_t)WarpOutputSetting::W1600x1200 },
            { "1920x1200", (uint32_t)WarpOutputSetting::W1920x1200 },
            { "3440x1440", (uint32_t)WarpOutputSetting::W3440x1440 },
            { "2560x1600", (uint32_t)WarpOutputSetting::W2560x1600 },
            { "3836x2156", (uint32_t)WarpOutputSetting::W3836x2156 },
            { "3840x2160", (uint32_t)WarpOutputSetting::W3840x2160 },
            { "4096x2160", (uint32_t)WarpOutputSetting::W4096x2160 },
            { "7680x4320", (uint32_t)WarpOutputSetting::W7680x4320 }
        };

        auto resolutionDropDownCB = [this](uint32_t clientID, const UiEnumOption& value, uint32_t) 
        {
            _wt3Pipeline->ChangeWarpOutput((WarpOutputSetting)value._userItemData);
        };        

        _warpOutputResolutionDropdown = warpOutputContainer->AddEnumControl("Set output", resolutionOptions, resolutionDropDownCB, "WarpOutput",
                                                                                (uint32_t)WarpOutputSetting::FOLLOW_HDMI_OUTPUT);
    }

#endif /* WARP_OUTPUT_CONTROL */

    // HDMI Output
    auto hdmiOutputContainer = std::make_shared<UiControlContainer>("HDMI Output", GetSettingsSectionName());

    // Add all supported formats initially
    // Then the list will be updated once the sink support is known
    std::vector<UiEnumOption> resolutionOptions = 
    {
        {"Follow Input", (uint32_t)HdmiOutputSetting::FOLLOW_HDMI_INPUT},
        {"1920x1080@60Hz", (uint32_t)HdmiOutputSetting::HD},
        {"3840x2160@30Hz", (uint32_t)HdmiOutputSetting::UHD30},
        {"3840x2160@60Hz", (uint32_t)HdmiOutputSetting::UHD},
        {"3840x2160@120Hz", (uint32_t)HdmiOutputSetting::UHD120},
        {"7680x4320@30Hz", (uint32_t)HdmiOutputSetting::UHD8K30}
    };      

    auto resolutionDropDownCB = [this](uint32_t clientID, const UiEnumOption& value, uint32_t) 
    {
        _wt3Pipeline->ChangeHdmiOutput((HdmiOutputSetting)value._userItemData);
    };

    _outputResolutionDropdown = hdmiOutputContainer->AddEnumControl("Set output", resolutionOptions, resolutionDropDownCB, "HdmiOutput", (uint32_t)HdmiOutputSetting::FOLLOW_HDMI_INPUT);
    _outputResolutionDropdown->Enable(false);

    _monitorName = hdmiOutputContainer->AddLabelControl("Monitor", "-");
    _outputResolution = hdmiOutputContainer->AddLabelControl("Resolution", "-");
    _outputRate = hdmiOutputContainer->AddLabelControl("Frame rate", "-");
    _outputColourSpace = hdmiOutputContainer->AddLabelControl("Color space", "-");
    _outputBitDepth = hdmiOutputContainer->AddLabelControl("Bit depth", "-");

    if(_enableDebugControls)
    {
        auto hdmiOutputDebugCB = [this](uint32_t) { _wt3Pipeline->HdmiOutputDebug(); };
        hdmiOutputContainer->AddButtonControl("Debug", hdmiOutputDebugCB);
    }

    auto miscContainer = std::make_shared<UiControlContainer>("Application", GetSettingsSectionName());

    // Add button to switch firmware if both files exist
    if(_wt3Pipeline->IsFirmwareSwitchAvailable())
    {
        auto switchFirmwareCB = [this](uint32_t) { _wt3Pipeline->SwitchFirmware(); };
        miscContainer->AddButtonControl("Switch firmware", easyWarp ? "Full warp" : "Easy warp", switchFirmwareCB);
    }

    auto startShutdownCB = [this](uint32_t) { _wt3Pipeline->StartShutdown(); };
    miscContainer->AddButtonControl("Shutdown", startShutdownCB);

    if (!_warpDialog)
    {
        int32_t verticalSpacing = 12;
        hdmiInputContainer->SetLeftAnchor({ ANCHOR_TYPE::PARENT_NEAR, 0 });
        hdmiInputContainer->SetTopAnchor({ ANCHOR_TYPE::PARENT_NEAR, 528 });
        hdmiInputContainer->SetRightAnchor({ ANCHOR_TYPE::FIXED_SIZE, panelWidth });
        hdmiInputContainer->SetBottomAnchor({ ANCHOR_TYPE::FIXED_SIZE, 0 });

        hdmiOutputContainer->SetLeftAnchor({ ANCHOR_TYPE::PARENT_NEAR, 0 });
        hdmiOutputContainer->SetTopAnchor({ ANCHOR_TYPE::SIBLING_FAR, hdmiInputContainer->GetID(), verticalSpacing });
        hdmiOutputContainer->SetRightAnchor({ ANCHOR_TYPE::FIXED_SIZE, panelWidth });
        hdmiOutputContainer->SetBottomAnchor({ ANCHOR_TYPE::FIXED_SIZE, 0 });

        miscContainer->SetLeftAnchor({ ANCHOR_TYPE::PARENT_NEAR, 0 });
        miscContainer->SetTopAnchor({ ANCHOR_TYPE::SIBLING_FAR, hdmiOutputContainer->GetID(), verticalSpacing });
        miscContainer->SetRightAnchor({ ANCHOR_TYPE::FIXED_SIZE, panelWidth });
        miscContainer->SetBottomAnchor({ ANCHOR_TYPE::FIXED_SIZE, 0 });
    }

    std::vector<std::shared_ptr<UiControlContainer>> uiElements {
        hdmiInputContainer,
        hdmiOutputContainer,
        mixerContainer,
#ifdef WARP_OUTPUT_CONTROL        
        warpOutputContainer,
#endif /* WARP_OUTPUT_CONTROL */
        miscContainer
    };

    return uiElements;  
}

void Wt3UiControls::UpdateInputConfig(const ImageConfig& inputConfig)
{
    std::string resolution = "-";
    std::string rate = "-";
    std::string colorSpace = "-";
    std::string bitDepth = "-";

    if (inputConfig.IsValid())
    {
        resolution = AtUtils::FormatString("%d x %d", inputConfig.Width(), inputConfig.Height());

        if ((inputConfig.FrameRate() % 100) == 0)
            rate = AtUtils::FormatString("%d", inputConfig.FrameRate() / 100);
        else
            rate = AtUtils::FormatString("%.2f", inputConfig.FrameRate() / 100.0f);

        rate += " Hz";     

        colorSpace = ColourSpaceToString(inputConfig.ColourSpace());
        bitDepth = std::to_string(ColourDepthToNumber(inputConfig.ColourDepth()));
    }

    _inputResolution->UpdateValue(resolution);
    _inputRate->UpdateValue(rate);
    _inputColourSpace->UpdateValue(colorSpace);
    _inputBitDepth->UpdateValue(bitDepth);    
}

void Wt3UiControls::UpdateOutputConfig(const ImageConfig& outputConfig,
                                       const ResolutionSupport& resolutionSupport)
{
    std::string resolution = "-";
    std::string rate = "-";
    std::string colorSpace = "-";
    std::string bitDepth = "-";
    std::string monitorName = "-";
    
    if (outputConfig.IsValid())
    {
        resolution = AtUtils::FormatString("%d x %d", outputConfig.Width(), outputConfig.Height());

        rate = AtUtils::FormatString("%d", outputConfig.FrameRate() / 100);
        rate += " Hz";

        colorSpace = ColourSpaceToString(outputConfig.ColourSpace());
        bitDepth = std::to_string(ColourDepthToNumber(outputConfig.ColourDepth()));

        monitorName = Wt3Pipeline::ReadSinkName(resolutionSupport);
    }

    _monitorName->UpdateValue(monitorName);
    _outputResolution->UpdateValue(resolution);
    _outputRate->UpdateValue(rate);
    _outputColourSpace->UpdateValue(colorSpace);
    _outputBitDepth->UpdateValue(bitDepth);

}

void Wt3UiControls::EnableResolutionDropdown(bool state) 
{
    if (_outputResolutionDropdown)
        _outputResolutionDropdown->Enable(state);
}

void Wt3UiControls::EnableDebugControls(bool enable)
{
    _enableDebugControls = enable;
}

void Wt3UiControls::UpdateOutputResolutionDropdown(ResolutionSupport supported)
{
    if (_outputResolutionDropdown)
    {
        std::vector<UiEnumOption> resolutionOptions = {{"1920x1080@60Hz", (uint32_t)HdmiOutputSetting::HD}};

        if(supported._uhd_supported)
        {
            resolutionOptions.emplace_back(UiEnumOption{"3840x2160@30Hz", (uint32_t)HdmiOutputSetting::UHD30});
            resolutionOptions.emplace_back(UiEnumOption{"3840x2160@60Hz", (uint32_t)HdmiOutputSetting::UHD});
        }

        // 4K@120 Mode
        static constexpr SwApi::hdmi_timing_t _2160p120{3840, 2160 , 120};

        if(SwApi::HdmiTimings::GetVicFromTiming(supported._vic_codes, &_2160p120) != SwApi::HdmiTimings::INVALID_VIC)
        {
            resolutionOptions.emplace_back(UiEnumOption{"3840x2160@120Hz", (uint32_t)HdmiOutputSetting::UHD120});
        }        

        if(supported._uhd8k_supported)
        {
            resolutionOptions.emplace_back(UiEnumOption{"7680x4320@30Hz", (uint32_t)HdmiOutputSetting::UHD8K30});
        }

        const auto prev_index = (std::size_t)_outputResolutionDropdown->GetSelectedIndex();

        // Remove old options
        while(_outputResolutionDropdown->GetLength() > 1)
        {
            std::size_t index = _outputResolutionDropdown->GetLength() - 1;
            const auto option = _outputResolutionDropdown->GetOption(index);
            _outputResolutionDropdown->RemoveEnumItem(index, option._label);
        }

        // Add new options
        for(const auto& opt: resolutionOptions)
            _outputResolutionDropdown->AddEnumItem(opt._label, opt._userItemData);

        // Enable selection if anything other than FullHD is supported by the sink
        EnableResolutionDropdown(supported._uhd_supported);

        const auto index = (prev_index ? std::min(prev_index, _outputResolutionDropdown->GetLength() - 1) : prev_index);
        // FOLLOW_HDMI_INPUT is always in the drop down list
        const auto value = index ? resolutionOptions[index - 1]._userItemData : (uint32_t)HdmiOutputSetting::FOLLOW_HDMI_INPUT;

        _outputResolutionDropdown->UpdateValue(value);
    }
}

void Wt3UiControls::SetOutputResolutionDropdown(HdmiOutputSetting resolution)
{
    if (_outputResolutionDropdown)
        _outputResolutionDropdown->UpdateValue((uint32_t)resolution);
}


