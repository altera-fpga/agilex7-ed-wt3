/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "IHdmiRedriver.h"
#include <vector>
#include <set>

namespace SwApi
{
    namespace HdmiRedriver
    {
        class HdmiRedriverImplementation : public SwApi::IHdmiRedriver
        {
            public:
                HdmiRedriverImplementation(Hapi::Hdmi21I2cPtr spHdmi21I2c);

            private:
                Hapi::Hdmi21I2cPtr _spHdmi21I2c = nullptr;
  
                //data structure holds info about the current hdmi sink
        };
    } // namespace HdmiRedriver

}
