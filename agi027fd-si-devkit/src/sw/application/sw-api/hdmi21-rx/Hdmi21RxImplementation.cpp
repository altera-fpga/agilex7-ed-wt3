/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Hdmi21RxImplementation.h"
#include "intel_hdmi21_rx.h"
#include "intel_hdmi21_rx_io.h"
#include "intel_hdmi21_rx_phy.h"
#include "intel_hdmi21_rx_cvi_regs.h"
#include "intel_hdmi21_common_return_types.h"

namespace SwApi
{

    std::shared_ptr<IHdmi21Rx> IHdmi21Rx::Create(Hapi::Hdmi21RxPtr spHdmi21Rx, Hapi::Hdmi21RxPhyPtr spHdmi21RxPhy)
    {
        return std::make_shared<Hdmi21Rx::Hdmi21RxImplementation>(spHdmi21Rx, spHdmi21RxPhy);
    }

    namespace Hdmi21Rx
    {

        Hdmi21RxImplementation::Hdmi21RxImplementation(Hapi::Hdmi21RxPtr spHdmi21Rx, Hapi::Hdmi21RxPhyPtr spHdmi21RxPhy)
        : m_spHdmi21Rx(spHdmi21Rx) ,
        m_spHdmi21RxPhy(spHdmi21RxPhy)
        {
           
        }

        bool Hdmi21RxImplementation::cviIsLocked()
        {
            intel_hdmi21_rx_status_t rx_status;
   
            intel_hdmi21_rx_get_status(m_spHdmi21Rx->GetInstance(), &rx_status);
            bool is_locked = (rx_status.video_locked > 0) && (rx_status.rx_locked > 0) && intel_hdmi21_rx_get_cvi_locked(m_spHdmi21Rx->GetInstance());

            return is_locked;
        }

        void Hdmi21RxImplementation::StartCvi()
        {
            if (m_spHdmi21Rx)
            {
                intel_hdmi21_rx_start_cvi(m_spHdmi21Rx->GetInstance());
            }
        }

        void Hdmi21RxImplementation::StopCvi()
        {
            if (m_spHdmi21Rx)
            {
                intel_hdmi21_rx_stop_cvi(m_spHdmi21Rx->GetInstance());
            }
        }

        void Hdmi21RxImplementation::RestartCvi()
        {
            if (m_spHdmi21Rx)
            {
                intel_hdmi21_rx_restart_cvi(m_spHdmi21Rx->GetInstance());
            }
        }

        void Hdmi21RxImplementation::Hotplug(uint32_t hpd)
        {
            if (m_spHdmi21Rx)
            {
                intel_hdmi21_rx_hotplug(m_spHdmi21Rx->GetInstance(), hpd);
            }
        }

        ImageConfig Hdmi21RxImplementation::GetInputImageConfig()
        {
            ImageConfig inputImageConfig{};

            const auto cvi_instance = &(m_spHdmi21Rx->GetInstance()->cvi);

            if(cvi_instance)
            {
                inputImageConfig.SetWidth(intel_hdmi21_rx_cvi_get_active_sample_count(cvi_instance));  //-- Width
                inputImageConfig.SetHeight(intel_hdmi21_rx_cvi_get_active_line_count_f0(cvi_instance)); //-- Using f0 height only
                inputImageConfig.SetFrameRate(0);  //we don't know the fps, use 0 as initialised placeholder
                inputImageConfig.SetInterlaced(intel_hdmi21_rx_cvi_is_interlaced(cvi_instance));

                if (inputImageConfig.Interlaced()) {
                    inputImageConfig.SetHeight(inputImageConfig.Height() + intel_hdmi21_rx_cvi_get_active_line_count_f1(cvi_instance)); // height is f0 + f1
                }

                //-- Get the color info
                TColourSpace colourSpace = TColourSpace::RGB;
                TColourDepth colourDepth = TColourDepth::BPC8;

                intel_hdmi_color_depth_t color_depth{};
                intel_hdmi_color_space_t color_space{};
                uint8_t full_range{};

                const int ret = intel_hdmi21_rx_get_color_information(m_spHdmi21Rx->GetInstance(), &color_depth, &color_space, &full_range);

                if(ret == intel_hdmi_success)
                {
                    switch(color_depth)
                    {
                        case intel_hdmi_color_depth_bpc_8:
                            colourDepth = TColourDepth::BPC8;
                        break;
                        case intel_hdmi_color_depth_bpc_10:
                            colourDepth = TColourDepth::BPC10;
                        break;
                        case intel_hdmi_color_depth_bpc_12:
                            colourDepth = TColourDepth::BPC12;
                        break;
                        case intel_hdmi_color_depth_bpc_16:
                            colourDepth = TColourDepth::BPC16;
                        break;
                        default:
                        break;
                    }

                    switch(color_space)
                    {
                        case intel_hdmi_color_space_rgb444:
                            colourSpace = TColourSpace::RGB;
                        break;
                        case intel_hdmi_color_space_yuv420:
                            colourSpace = TColourSpace::Y420;
                        break;
                        case intel_hdmi_color_space_yuv422:
                            colourSpace = TColourSpace::Y422;
                        break;
                        case intel_hdmi_color_space_yuv444:
                            colourSpace = TColourSpace::Y444;
                        break;
                        default:
                        break;
                    }                    
                }

                inputImageConfig.SetColourDepth(colourDepth);
                inputImageConfig.SetColourSpace(colourSpace);
           
                //extract the avi info
                uint32_t avi_pckt_data[15];
                intel_hdmi21_rx_avi_pckt_data(m_spHdmi21Rx->GetInstance(), avi_pckt_data);  
                inputImageConfig.SetColourimetry(((avi_pckt_data[2] >> 6) & 0x3) | ((avi_pckt_data[3] << 2) & 0xFC)); 
                inputImageConfig.SetColourRange(0);
                
                if (inputImageConfig.ColourSpace() == TColourSpace::Y420) {
                    inputImageConfig.SetWidth(inputImageConfig.Width() << 1); // width is reported as half for 420
                }

                static constexpr uint32_t PIXEL_PER_CLOCK = 8;
                const auto pixel_clock = intel_hdmi21_rx_cvi_get_vid_frequency(cvi_instance);
                const auto width_total = intel_hdmi21_rx_cvi_get_total_sample_count(cvi_instance);
                const auto height_total = intel_hdmi21_rx_cvi_get_total_line_count_f0(cvi_instance);
                const float frame_rate = (static_cast<float>(pixel_clock) * PIXEL_PER_CLOCK) / (width_total * height_total);
                const auto frame_rate_centi = static_cast<uint32_t>(frame_rate * 100);
                inputImageConfig.SetFrameRate(frame_rate_centi);
            }

            return inputImageConfig;
        }
    }
}