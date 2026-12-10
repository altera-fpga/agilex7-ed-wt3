/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "IHdmi21Rx.h"
#include <vector>
#include <set>


namespace SwApi
{
    namespace Hdmi21Rx
    {
        class Hdmi21RxImplementation : public IHdmi21Rx
        {
            public:
                Hdmi21RxImplementation(Hapi::Hdmi21RxPtr spHdmi21Rx, Hapi::Hdmi21RxPhyPtr spHdmi21RxPhy);

                void StartCvi();
                void StopCvi();
                void RestartCvi();
                void Hotplug(uint32_t hpd);
                bool cviIsLocked() override;
                ImageConfig GetInputImageConfig() override;

            private:
                Hapi::Hdmi21RxPtr m_spHdmi21Rx;
                Hapi::Hdmi21RxPhyPtr m_spHdmi21RxPhy;

                ImageConfig   m_currentImageConfig;

        };
    } // namespace Hdmi21Rx

   namespace Hdmi21RxPhy
    {
        class Hdmi21RxPhyImplementation : public SwApi::IHdmi21RxPhy 
        {
        public:
            Hdmi21RxPhyImplementation( Hapi::Hdmi21RxPhyPtr spHdmi21RxPhy);
        private:
            Hapi::Hdmi21RxPtr m_spHdmi21Rx;
            Hapi::Hdmi21RxPhyPtr m_spHdmi21RxPhy;

        };

    } // namespace Hdmi21RxPhy
}
