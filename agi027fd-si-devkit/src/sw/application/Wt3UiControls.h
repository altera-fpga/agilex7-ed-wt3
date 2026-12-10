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
#include "Wt3Pipeline.h"

class Wt3UiControls: public IpUiControls
{
public:
    Wt3UiControls(std::shared_ptr<Wt3Pipeline> wt3Pipeline, bool warpDialog);
    virtual ~Wt3UiControls() = default;
    std::vector<std::shared_ptr<UiControlContainer>> AddUiElements() override;
    std::string GetSettingsSectionName() override { return "Wt3Pipeline"; }

    void UpdateInputConfig(const ImageConfig& input_config);
    void UpdateOutputConfig(const ImageConfig& output_config,
                            const ResolutionSupport& resolutionSupport);
    void UpdateOutputResolutionDropdown(ResolutionSupport supported);
    void SetOutputResolutionDropdown(HdmiOutputSetting resolution);
    void EnableResolutionDropdown(bool state);
    void EnableDebugControls(bool enable);

private:
   
    std::shared_ptr<Wt3Pipeline> _wt3Pipeline;
    bool _warpDialog;

    // HDMI Input
    std::shared_ptr<UiControlItemLabel>	_inputResolution;
    std::shared_ptr<UiControlItemLabel>	_inputRate;
    std::shared_ptr<UiControlItemLabel>	_inputColourSpace;
    std::shared_ptr<UiControlItemLabel>	_inputBitDepth;

    // Warp
    std::shared_ptr<UiControlItemBoolean> _warpBypassCheckbox;

#ifdef WARP_OUTPUT_CONTROL    
    std::shared_ptr<UiControlItemEnum>  _warpOutputResolutionDropdown;
#endif /* WARP_OUTPUT_CONTROL */    

    // HDMI Output
    std::shared_ptr<UiControlItemEnum>  _outputResolutionDropdown;
    std::shared_ptr<UiControlItemEnum>  _outputFrameRateDropdown;
    std::shared_ptr<UiControlItemLabel>	_monitorName;
    std::shared_ptr<UiControlItemLabel>	_outputResolution;
    std::shared_ptr<UiControlItemLabel>	_outputRate;
    std::shared_ptr<UiControlItemLabel>	_outputColourSpace;
    std::shared_ptr<UiControlItemLabel>	_outputBitDepth;

    bool _enableDebugControls = false;
};
