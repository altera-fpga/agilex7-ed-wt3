/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "IHdmi21Tx.h"
#include "hdmi21_utils.h"

namespace SwApi
{
    namespace Hdmi21Tx
    {
        class Hdmi21TxImplementation : public SwApi::IHdmi21Tx
        {
            public:
                Hdmi21TxImplementation(Hapi::Hdmi21TxPtr spHdmi21Tx, Hapi::Hdmi21TxPhyPtr spHdmi21TxPhy);

                void Setup(ImageConfig defaultConfig) override;
                bool HotplugDetected() override;
                ResolutionSupport GetResolutionSupport() override;
                bool SetVideoStandard(const VideoStandard& video_standard) override;
                bool CheckLinkTrained() override;
                bool EnableTx(bool state) override;
                void SetOutFreqCallback(IHdmi21Tx::OutFreqCallback outFreqCallback) override;

                const cvo_params_t* GetCurrentTiming() const { return m_pCurrentTiming; }

                void Debug() const;

            private:
                Hapi::Hdmi21TxPtr m_spHdmi21Tx;
                Hapi::Hdmi21TxPhyPtr m_spHdmi21TxPhy;

                IHdmi21Tx::OutFreqCallback m_outFreqCallback; ///< A callback to be called each time the i2c is reconfigured

                bool m_link_trained = false;
                int m_frl_rate = 0;
                uint8_t m_prev_tx_hpd = 0;

                ResolutionSupport m_sink_format_support;
                ImageConfig m_requested_output_image_config;
                ImageConfig m_output_image_config;

                const cvo_params_t* m_pCurrentTiming = nullptr;
  
                int CheckHdmiEdidChecksum(uint8_t* edidBlockData);
                int CheckHdmiEdid(uint8_t* edidBlock0Data, uint8_t* extBlockData, ResolutionSupport *formatSupport);

                void SetHdmiOutput(intel_hdmi21_tx_instance_t* tx_core, intel_hdmi21_tx_phy_instance_t* tx_phy, ImageConfig output_image_config);
                bool HdmiFrlLinkTrain(intel_hdmi21_tx_instance_t* tx_core, int &frl_rate, bool enable_stdout);
        };
    } // namespace Hdmi21Tx

}
