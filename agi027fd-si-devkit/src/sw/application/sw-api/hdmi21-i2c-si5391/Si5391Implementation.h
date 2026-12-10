/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "ISi5391.h"
#include <vector>
#include <set>

namespace SwApi
{
    namespace Si5391
    {
        class Si5391Implementation : public SwApi::ISi5391
        {
            public:
                Si5391Implementation(Hapi::Hdmi21I2cPtr spHdmi21I2c);

                void Setup() override;
                bool OutFreqCallback(long freq, unsigned char divider5, unsigned char divider6) override;

            private:
                Hapi::Hdmi21I2cPtr _spHdmi21I2c = nullptr;
  
                //data structure holds info about the current hdmi sink
        };
    } // namespace Si5391

}
