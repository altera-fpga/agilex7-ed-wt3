/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "HdmiRedriverImplementation.h"
#include "intel_hdmi21_common_i2c.h"
#include "HdmiRedriver.h"

namespace SwApi
{

    std::shared_ptr<IHdmiRedriver> IHdmiRedriver::Create(Hapi::Hdmi21I2cPtr spHdmi21I2c)
    {
        return std::make_shared<HdmiRedriver::HdmiRedriverImplementation>(spHdmi21I2c);
    }

    namespace HdmiRedriver
    {

        HdmiRedriverImplementation::HdmiRedriverImplementation(Hapi::Hdmi21I2cPtr spHdmi21I2c)
        : _spHdmi21I2c(spHdmi21I2c)
        {
            hdmi_redriver_init(_spHdmi21I2c->GetInstance());
        }

       
    }
}