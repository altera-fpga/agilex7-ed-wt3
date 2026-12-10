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
//! @brief HDMI 2.1 Rx Phy definitions
//!
//! @file HapiIntelHdmi21RxPhy.h
//!
//! @class Hdmi21RxPhy
//!
//--------------------------------------------------------------------------

#pragma once

#include "intel_hdmi21_rx_phy.h"
#include "HapiItem.h"

namespace Hapi
{    
    using Hdmi21RxPhy = HapiItem<   int, intel_hdmi21_rx_phy_instance, intel_hdmi21_rx_phy_init, {FPGA_CAPABILITY::IntelHDMI21RxPhy,"hdmi_rx_phy"}>;
    using Hdmi21RxPhyPtr = std::shared_ptr<Hdmi21RxPhy>;    
      
}