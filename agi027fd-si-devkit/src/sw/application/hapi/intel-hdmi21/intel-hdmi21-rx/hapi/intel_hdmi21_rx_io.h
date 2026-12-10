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
//! @brief The HDMI 2.1 RX input output defintions
//!
//! @file intel_hdmi21_rx_io.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "HapiRegisterAccess.h"

typedef void*  intel_hdmi21_rx_base_t; ///< the definition of the instance accessor, on Nios this is simply the base address of the core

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
#define rx_read_reg(instance, x) HapiReadRegister(instance->base, (x))

//----------------------------------------------------------------------
//!
//! @brief HapiWriteRegister - Define for a HAPI register write access on a hdmi 2.1 Rx instance.
//!
//! @param[in]  rx_write_reg, pointer to a intel_hdmi21_rx_instance structure (or derived structure)
//! @param[in]  reg, register offset from the base of the register map
//! @param[in]  value, the 32-bit value to write
//!
//! @pre        reg must be a valid register offset for the given intel_hdmi21_rx_instance
//!
//----------------------------------------------------------------------
#define rx_write_reg(instance, x, y) HapiWriteRegister(instance->base, (x), (y))

#ifdef __cplusplus
}
#endif /* __cplusplus */


