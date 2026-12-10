/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <algorithm>
#include <unordered_map>
#include "HdmiTimings.h"

namespace SwApi
{

const hdmi_timing_t* HdmiTimings::GetTimingFromVic(const uint32_t vic)
{
    const hdmi_timing_t* t{nullptr};

    using vic_timing_map_t = std::unordered_map<uint32_t, hdmi_timing_t>;
    
    static const vic_timing_map_t timing_map = {
        {  4, {1280,  720,  60}},  // 720p60
        { 16, {1920, 1080,  60}},  // 1080p60
        { 95, {3840, 2160,  30}},  // 2160p30
        { 96, {3840, 2160,  50}},  // 2160p50
        { 97, {3840, 2160,  60}},  // 2160p60
        {117, {3840, 2160, 100}},  // 2160p100
        {118, {3840, 2160, 120}},  // 2160p120
        {196, {7680, 4320,  30}},  // 4320p30
        {199, {7680, 4320,  60}},  // 4320p60
    };

    if(const auto p = timing_map.find(vic); p != timing_map.end())
        t = &(p->second);

    return t;
}


uint32_t HdmiTimings::GetVicFromTiming(const std::vector<uint8_t>& vics, const hdmi_timing_t* t)
{
    const auto p = std::find_if(vics.begin(), vics.end(), [t](const uint32_t& v)->bool {
        const auto _t = GetTimingFromVic(v);
        return _t && (_t->_width_active == t->_width_active)
            && (_t->_height_active == t->_height_active)
            && (_t->_frame_rate == t->_frame_rate);
    });

    uint32_t vic = INVALID_VIC;

    if(p != vics.end())
        vic = static_cast<uint32_t>(vics[std::distance(p, vics.begin())]);

    return vic;
}


std::string HdmiTimings::HdmiTimingToString(const hdmi_timing_t* t)
{
    std::string s{"N/A"};

    if(t)
    {
        s = std::to_string(t->_width_active);
        s += "x";
        s += std::to_string(t->_height_active);
        s += "@";
        s += std::to_string(t->_frame_rate);
    }

    return s;
} 

}  // namespace SwApi