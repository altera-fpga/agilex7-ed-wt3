/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include <functional>
#include "HapiIntelHdmi21Tx.h"
#include "HapiIntelHdmi21TxPhy.h"
#include "VideoStandard.h"
#include "hdmi21_utils.h"

namespace SwApi
{
    class IHdmi21Tx
    {
    public:
        using OutFreqCallback = std::function<void(long, unsigned char, unsigned char)>;

        static std::shared_ptr<IHdmi21Tx> Create(Hapi::Hdmi21TxPtr spHdmi21Tx,  Hapi::Hdmi21TxPhyPtr spHdmi21TxPhy);
        virtual ~IHdmi21Tx() {}

        // IMiscHdmiOutput interface
        virtual void Setup(ImageConfig defaultConfig) = 0;
        virtual bool HotplugDetected() = 0;
        virtual ResolutionSupport GetResolutionSupport() = 0;
        virtual bool SetVideoStandard(const VideoStandard& video_standard) = 0;
        virtual bool CheckLinkTrained() = 0;
        virtual bool EnableTx(bool state) = 0;
        virtual void SetOutFreqCallback(OutFreqCallback outFreqCallback) = 0;
    };
 
}
