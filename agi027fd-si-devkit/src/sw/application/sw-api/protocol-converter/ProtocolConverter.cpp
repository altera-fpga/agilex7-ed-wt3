/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "ProtocolConverter.h"
#include "intel_vvp_protocol_converter.h"

#include <cmath>

namespace SwApi
{
    ProtocolConverter::ProtocolConverter(Hapi::VvpProtocolConverterPtr spVvpProtocolConverter)
    :   m_spVvpProtocolConverter(spVvpProtocolConverter)
    {

    }

    eIntelVvpProtocolConvConversionMode ProtocolConverter::GetConversionMode() {
        return intel_vvp_protocol_conv_get_conversion_mode(m_spVvpProtocolConverter->GetInstance());
    }

    bool ProtocolConverter::GetDebugEnabled() {
        return intel_vvp_protocol_conv_get_debug_enabled(m_spVvpProtocolConverter->GetInstance());
    }

    uint8_t ProtocolConverter::GetStatus() {
        return intel_vvp_protocol_conv_get_status(m_spVvpProtocolConverter->GetInstance());
    }

    bool ProtocolConverter::IsRunning() {
        return intel_vvp_protocol_conv_is_running(m_spVvpProtocolConverter->GetInstance());
    }

    bool ProtocolConverter::HasReceviedField() {
        return intel_vvp_protocol_has_received_field(m_spVvpProtocolConverter->GetInstance());
    }
    
    bool ProtocolConverter::LastFieldBroken() {
        return intel_vvp_protocol_was_last_field_broken(m_spVvpProtocolConverter->GetInstance());
    }

    uint16_t ProtocolConverter::GetFieldCount() {
        return intel_vvp_protocol_conv_get_field_count(m_spVvpProtocolConverter->GetInstance());
    }

    uint32_t ProtocolConverter::GetVipWidth() {
        return intel_vvp_protocol_conv_get_vip_width(m_spVvpProtocolConverter->GetInstance());
    }

    uint32_t ProtocolConverter::GetVipHeight() {
        return intel_vvp_protocol_conv_get_vip_height(m_spVvpProtocolConverter->GetInstance());
    }

    uint8_t ProtocolConverter::GetVipInterlace() {
        return intel_vvp_protocol_conv_get_vip_interlace(m_spVvpProtocolConverter->GetInstance());
    }

    int ProtocolConverter::Enable(bool enabled) {
        return intel_vvp_protocol_conv_enable(m_spVvpProtocolConverter->GetInstance(),enabled);
    }

    int ProtocolConverter::Start() {
        return intel_vvp_protocol_conv_start(m_spVvpProtocolConverter->GetInstance());
    }

    int ProtocolConverter::Stop() {
        return intel_vvp_protocol_conv_stop(m_spVvpProtocolConverter->GetInstance());
    }

    int ProtocolConverter::ResetFieldCount() {
        return intel_vvp_protocol_conv_reset_field_count(m_spVvpProtocolConverter->GetInstance());
    }

    void ProtocolConverter::SetVideoStandard(const VideoStandard& vs) {
        if(vs.IsValid())
        {
            auto conversion_mode = GetConversionMode();

            if((conversion_mode == kIntelVvpProtocolConvVipToVvpFull) or
                (conversion_mode == kIntelVvpProtocolConvVvpLiteToVvpFull))
            {
                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_WIDTH_REG,        vs.Width());
                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_HEIGHT_REG,       vs.Height());
                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_INTERLACE_REG,    vs.Interlaced() ? 0x1 : 0x0);
                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_BPS_CODE_REG,     vs.ColourDepth() == TColourDepth::BPC8 ? 0x0 : 0x1);
                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_COLORSPACE_REG,   vs.ColourSpace() == TColourSpace::RGB ? 0x0 : 0x1);

                uint32_t chromaSamplingValue = 0;

                if (vs.ColourSpace() == TColourSpace::Y420)
                    chromaSamplingValue = 0;
                else if (vs.ColourSpace() == TColourSpace::Y422)
                    chromaSamplingValue = 2;
                else
                    chromaSamplingValue = 3;

                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_SUBSAMPLING_REG,   chromaSamplingValue);

                static constexpr uint32_t vvpCositeCode = 0;
                INTEL_VVP_PROTOCOL_CONV_REG_IOWR(m_spVvpProtocolConverter->GetInstance(), INTEL_VVP_CORE_IMG_INFO_COSITING_REG,       vvpCositeCode);
            }
        }
    }

} // namespace SwApi