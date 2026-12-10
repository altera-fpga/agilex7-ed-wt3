/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "HapiVvpProtocolConverter.h"
#include "VideoStandard.h"
#include <vector>
#include <set>

namespace SwApi
{
    class ProtocolConverter
    {
    public:
        ProtocolConverter(  Hapi::VvpProtocolConverterPtr spVvpProtocolConverter);
        eIntelVvpProtocolConvConversionMode GetConversionMode();
        bool GetDebugEnabled();
        uint8_t GetStatus();
        bool IsRunning();
        bool HasReceviedField();
        bool LastFieldBroken();
        uint16_t GetFieldCount();
        uint32_t GetVipWidth();
        uint32_t GetVipHeight();
        uint8_t GetVipInterlace();
        int Enable(bool enabled);
        int Start();
        int Stop();
        int ResetFieldCount();

        void SetVideoStandard(const VideoStandard& vs);

    private:
        Hapi::VvpProtocolConverterPtr m_spVvpProtocolConverter;
    };

} // namespace SwApi