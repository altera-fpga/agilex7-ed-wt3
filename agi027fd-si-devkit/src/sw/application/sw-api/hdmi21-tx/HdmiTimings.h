/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include <cstdint>
#include <string>
#include <vector>


namespace SwApi
{

struct hdmi_timing_t
{
    uint32_t _width_active;
    uint32_t _height_active;
    uint32_t _frame_rate;
};


class HdmiTimings
{
public:
    static constexpr uint32_t INVALID_VIC = 0x100;

    static const hdmi_timing_t* GetTimingFromVic(const uint32_t vic);
    static uint32_t GetVicFromTiming(const std::vector<uint8_t>& vics, const hdmi_timing_t* t);
    static std::string HdmiTimingToString(const hdmi_timing_t* t);
};


}