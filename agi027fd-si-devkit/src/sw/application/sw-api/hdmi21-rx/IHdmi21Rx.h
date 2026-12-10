/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "HapiIntelHdmi21Rx.h"
#include "HapiIntelHdmi21RxPhy.h"
#include "VideoStandard.h"
#include <filesystem>

namespace SwApi
{
    class IHdmi21Rx
    {
    public:
        static std::shared_ptr<IHdmi21Rx> Create(Hapi::Hdmi21RxPtr spHdmi21Rx ,Hapi::Hdmi21RxPhyPtr spHdmi21RxPhy);
        virtual ~IHdmi21Rx() {}

        // IHdmi21Rx interface
        virtual void StartCvi() = 0;
        virtual void StopCvi() = 0;
        virtual void RestartCvi() = 0;
        virtual void Hotplug(uint32_t hpd) = 0;
        virtual bool cviIsLocked() = 0;
        virtual ImageConfig GetInputImageConfig() = 0;
    };

    class IHdmi21RxPhy
    {
    public:
        static std::shared_ptr<IHdmi21RxPhy> Create();
        virtual ~IHdmi21RxPhy() {}
    };
}
