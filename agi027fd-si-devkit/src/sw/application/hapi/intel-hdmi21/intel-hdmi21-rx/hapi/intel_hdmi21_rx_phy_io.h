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
//! @brief The HDMI 2.1 RX PHY input output defintions
//!
//! @file intel_hdmi21_rx_phy_io.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>

#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "HapiRegisterAccess.h"

 typedef void* intel_hdmi21_rx_phy_base_t;

 //----------------------------------------------------------------------
 //!
 //! @brief rx_write_reg - Define for a HAPI register read access on a hdmi 2.1 Rx instance.
 //!
 //! @param[in]  instance, pointer to a intel_hdmi21_rx_instance structure (or derived structure)
 //! @param[in]  reg, register offset from the base of the register map
 //!
 //! @return the 32-bit value read
 //!
 //! @pre        reg must be a valid register offset for the given intel_hdmi21_rx_instance
 //!
 //----------------------------------------------------------------------
#define rx_phy_read_reg(instance, x) HapiReadRegister(instance->base, (x))

 //----------------------------------------------------------------------
 //!
 //! @brief rx_write_reg - Define for a HAPI register read access on a hdmi 2.1 Rx instance.
 //!
 //! @param[in]  instance, pointer to a intel_hdmi21_rx_instance structure (or derived structure)
 //! @param[in]  reg, register offset from the base of the register map
 //!
 //! @return the 32-bit value read
 //!
 //! @pre        reg must be a valid register offset for the given intel_hdmi21_rx_instance
 //!
 //----------------------------------------------------------------------
#define rx_phy_write_reg(instance, x, y) HapiWriteRegister(instance->base, (x), (y))

#ifdef __cplusplus
}
#endif /* __cplusplus */


