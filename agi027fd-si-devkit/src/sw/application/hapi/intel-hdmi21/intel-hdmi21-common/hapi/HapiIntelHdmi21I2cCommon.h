/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

//--------------------------------------------------------------------------
//!
//! @brief Common parts of the HDMI 2.1 implementation
//!
//! @file HapiIntelHdmi21I2cCommon.h
//!
//--------------------------------------------------------------------------

#pragma once

#include "intel_hdmi21_common_i2c.h"
#include "HapiItem.h"

namespace Hapi
{
    //----------------------------------------------------------------------
    //!
    //! @brief Hdmi21I2c - Class definition of HDMI 2.1 I2C controller
    //!
    //----------------------------------------------------------------------
    class Hdmi21I2c : public HapiItem<int, intel_hdmi_common_i2c_instance_t, nullptr, {FPGA_CAPABILITY::IntelI2CMaster}>
	{
	public:

        Hdmi21I2c(uint32_t sys_clk):
            _sys_clk{sys_clk}
        {
        }

        bool InitializeInstance() override
        {
            int rv = intel_hdmi_common_i2c_init(GetInstance(), this, _sys_clk);
            return rv == 0;
        }

    private:
        uint32_t _sys_clk;
	};

    using Hdmi21I2cPtr = std::shared_ptr<Hdmi21I2c>;
}