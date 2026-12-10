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
//! @brief The HDMI 2.1 common I2C I/O  definitions
//!
//! @file intel_hdmi21_common_i2c_io.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "HapiRegisterAccess.h"

typedef void* intel_hdmi_common_i2c_base_t; ///< the definition of the instance accessor, on Nios this is simply the base address of the core

//--------------------------------------------------------------------------
//!
//! @brief i2c_read_reg - Define for a HAPI register read access on a hdmi I2C instance.
//!
//! @param[in]  instance - void * - pointer to a intel_hdmi21_rx_instance structure (or derived structure)
//! @param[in]  x - uint32_t - register offset from the base of the register map
//!
//! @return the 32-bit value read
//!
//! @pre        reg must be a valid register offset for the given vvp_core instance
//!
//--------------------------------------------------------------------------
#define i2c_read_reg(instance, x) HapiReadRegister(instance->base, (x))

//--------------------------------------------------------------------------
//!
//! @brief i2c_write_reg - Define for a HAPI register write access on a hdmi I2C instance.
//!
//! @param[in]  instance - void * - pointer to a intel_hdmi21_rx_instance structure (or derived structure)
//! @param[in]  x - uint32_t - register offset from the base of the register map
//! @param[in]  y - uint32_t - the 32-bit value to write
//!
//! @pre        reg must be a valid register offset for the given intel_hdmi21_rx_instance
//!
//--------------------------------------------------------------------------
#define i2c_write_reg(instance, x,y) HapiWriteRegister(instance->base, (x), (y))

//--------------------------------------------------------------------------
//!
//! @brief Define for a HAPI sleep function for the hdmi I2C instance.
//!
//! @param[in]  timeout, the 32-bit timeout value
//!
//--------------------------------------------------------------------------
#define i2c_wait_us(timeout) usleep((timeout))

#ifdef __cplusplus
}
#endif /* __cplusplus */
