/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "HapiItem.h"
#include "intel_hdmi21_tx_phy.h"

namespace Hapi
{    
    using Hdmi21TxPhy = HapiItem<   int, intel_hdmi21_tx_phy_instance, intel_hdmi21_tx_phy_init, {FPGA_CAPABILITY::IntelHDMI21TxPhy}>;
    using Hdmi21TxPhyPtr = std::shared_ptr<Hdmi21TxPhy>;    
  
}