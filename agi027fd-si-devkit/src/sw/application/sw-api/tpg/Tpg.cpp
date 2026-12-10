/*******************************************************************************
Copyright (C) Altera Corporation
 
This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Tpg.h"

namespace SwApi {

std::shared_ptr<Tpg> Tpg::Create(Hapi::VvpTpgPtr spTpg,
                                   uint32_t initialOutputWidth,
                                   uint32_t initialOutputHeight)
{
    return std::make_shared<Tpg>(spTpg, initialOutputWidth, initialOutputHeight);
}


Tpg::Tpg(Hapi::VvpTpgPtr spTpg,
                                     uint32_t initialOutputWidth,
                                     uint32_t initialOutputHeight,
                                     bool isProgressive)
                                     : _spTpg(spTpg)
                                     , _isEnabled(false)
{
    // Set the output width and height.
    SetOutputResolution(initialOutputWidth, initialOutputHeight);

    // Set interlace setting to progressive.
    intel_vvp_core_set_img_info_interlace(_spTpg->GetInstance(), 3);

    // Read available patterns
    for(auto i = 0; i < GetNumberOfPatternsAvailable(); ++i)
    {
        intel_vvp_tpg_pattern pattern{};
        intel_vvp_tpg_get_pattern_data(_spTpg->GetInstance(), i, &pattern);
        _patterns.emplace_back(pattern);
    }
}

bool Tpg::SetEnable(bool enable)
{
    if (intel_vvp_tpg_enable(_spTpg->GetInstance(), enable) == kIntelVvpCoreOk)
    {
        _isEnabled = enable;
        CommitWrites();
    }

    return _isEnabled;
}

bool Tpg::GetEnable()
{
    return _isEnabled;
}

uint8_t Tpg::GetBitsPerSample()
{
    return intel_vvp_tpg_get_bits_per_sample(_spTpg->GetInstance());
}

uint8_t Tpg::GetNumberOfPatternsAvailable()
{
    return intel_vvp_tpg_get_num_patterns(_spTpg->GetInstance());
}

bool Tpg::SetSelectedPattern(const intel_vvp_tpg_pattern& pattern)
{
    bool ret = false;

    const auto it = std::ranges::find_if(_patterns, 
        [&pattern](const intel_vvp_tpg_pattern& p) {
            return (p.type == pattern.type) && (p.color == pattern.color);
        });

    if (it != _patterns.end()) {
        auto index = std::ranges::distance(_patterns.begin(), it);

        if(intel_vvp_tpg_set_pattern(_spTpg->GetInstance(), static_cast<uint8_t>(index)) == kIntelVvpCoreOk)
        {
            if(CommitWrites())
            {
                _lastSelectedPattern = pattern;
                ret =  true;
            }
        }
        // use index...
    }

    return ret;
}

intel_vvp_tpg_pattern Tpg::GetLastSelectedPattern()
{
    return _lastSelectedPattern;
}

bool Tpg::SetOutputResolution(uint32_t width, uint32_t height)
{
    bool ret = false;
    const auto instance = _spTpg->GetInstance();

    if(intel_vvp_core_set_img_info_width(instance, width) == kIntelVvpCoreOk)
    {
        if (intel_vvp_core_set_img_info_height(instance, height) == kIntelVvpCoreOk)
        {
            if(CommitWrites())
            {
                _outputWidth = width;
                _outputHeight = height;
                ret = true;
            }
        }
    }

    return ret;
}

std::pair<uint32_t, uint32_t> Tpg::GetOutputResolution()
{
    return std::make_pair(_outputWidth, _outputHeight);
}

bool Tpg::SetColorsForUniformPattern(uint16_t color1, uint16_t color2, uint16_t color3)
{
    bool ret = false;

    if (intel_vvp_tpg_set_colors(_spTpg->GetInstance(), color1, color2, color3) == kIntelVvpCoreOk)
    {
        if(CommitWrites())
        {
            _color1 = color1; _color2 = color2; _color3 = color3;
            ret = true;
        }
    }

    return ret;
}

std::tuple<uint16_t, uint16_t, uint16_t> Tpg::GetColorsForUniformPattern()
{
    return {_color1, _color2, _color3};
}

bool Tpg::SetZonePlateOrigin(uint16_t x_coord, uint16_t y_coord)
{
    if (intel_vvp_tpg_set_zone_plate_origin(_spTpg->GetInstance(), x_coord, y_coord) == kIntelVvpCoreOk)
    {
        if(CommitWrites())
        {
            return true;
        }
    }

    return false;
}

std::pair<uint16_t, uint16_t> Tpg::GetZonePlateOrigin(void)
{
    uint16_t x_coord;
    uint16_t y_coord;

    if (intel_vvp_tpg_get_zone_plate_origin(_spTpg->GetInstance(), &x_coord, &y_coord) == kIntelVvpCoreOk)
    {
        return {x_coord, y_coord};
    }

    return {0, 0};
}

bool Tpg::SetZonePlateFactors(uint16_t scaling_factor, uint16_t fine_tune_factor)
{
    if (intel_vvp_tpg_set_zone_plate_factors(_spTpg->GetInstance(), scaling_factor, fine_tune_factor) == kIntelVvpCoreOk)
    {
        CommitWrites();
        return true;
    }

    return false;
}

std::pair<uint16_t, uint16_t> Tpg::GetZonePlateFactors(void)
{
    uint16_t scaling_factor;
    uint16_t fine_tune_factor;

    if (intel_vvp_tpg_get_zone_plate_origin(_spTpg->GetInstance(), &scaling_factor, &fine_tune_factor) == kIntelVvpCoreOk)
    {
        return {scaling_factor, fine_tune_factor};
    }

    return {0, 0};
}

bool Tpg::CommitWrites()
{
    return (kIntelVvpCoreOk == intel_vvp_tpg_commit_writes(_spTpg->GetInstance()));
}

} // namespace SwApi
