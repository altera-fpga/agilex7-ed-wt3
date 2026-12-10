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
//! @brief The HDMI 2.1 common I2C defintions
//!
//! @file intel_hdmi21_common_i2c.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>
#include "intel_hdmi21_common_i2c_io.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_instance - Typedef struct for the common i2c instance
//!
//----------------------------------------------------------------------
typedef struct intel_hdmi_common_i2c_instance
{
	intel_hdmi_common_i2c_base_t base;
} intel_hdmi_common_i2c_instance_t;

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_init - Intialisation of the I2C
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] base - intel_hdmi_common_i2c_base_t - Pointer to the hdmi base instance
//! @param[in] sys_clk - uint32_t - The value of the sytem clock
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi_common_i2c_init(intel_hdmi_common_i2c_instance_t* instance, intel_hdmi_common_i2c_base_t base, uint32_t sys_clk);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_write_simple - Simple I2C write function
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] address - uint8_t - The address to write to
//! @param[in] data - uint8_t - The data value to be written
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi_common_i2c_write_simple(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_read_simple - Simple I2C read function
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] address - uint8_t - The address to read from
//!
//! @return uint8_t - The data value read
//!
//----------------------------------------------------------------------
uint8_t intel_hdmi_common_i2c_read_simple(intel_hdmi_common_i2c_instance_t* instance, uint8_t address);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_write_extended - I2C function to write extended data
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] address - uint8_t - The address to write to
//! @param[in] reg - uint8_t - The register address to write
//! @param[in] data - uint8_t - The data value to write
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi_common_i2c_write_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg, uint8_t data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_read_extended - I2C function to read extended data
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] address - uint8_t - The address to read
//! @param[in] reg - uint8_t - The register address to read
//!
//! @return uint8_t - The data value read
//!
//----------------------------------------------------------------------
uint8_t intel_hdmi_common_i2c_read_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_burst_read_extended - I2C function to read a block of data 
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] address - uint8_t - The address to read
//! @param[in] reg - uint8_t - The register address to read
//! @param[in] burst_size - uint8_t - The size of the data block to read
//! @param[out] data - uint8_t * - The address of read data
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi_common_i2c_burst_read_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg, uint8_t burst_size, uint8_t* data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_burst_write_extended - I2C function to write a block of data
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//! @param[in] address - uint8_t -The address to write
//! @param[in] reg - uint8_t - The register address to write
//! @param[in] burst_size - uint8_t - The size of the data block to write
//! @param[in] data - uint8_t * - The address of data to write
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi_common_i2c_burst_write_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg, uint8_t burst_size, uint8_t* data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_wait_busy - Wait on the I2C if busy
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi_common_i2c_wait_busy(intel_hdmi_common_i2c_instance_t* instance);
//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_transfer_command_fill - Read the transfer command fifo register
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//!
//! @return uint32_t - The value of the transfer command fifo register
//!
//----------------------------------------------------------------------
uint32_t intel_hdmi_common_i2c_transfer_command_fill(intel_hdmi_common_i2c_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_receive_data_fill - Read the rx data fifo level
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//!
//! @return uint32_t - The value of the rx data fifo register
//!
//----------------------------------------------------------------------
uint32_t intel_hdmi_common_i2c_receive_data_fill(intel_hdmi_common_i2c_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi_common_i2c_clear_isr - Clear the I2C isr register
//!
//! @param[in] instance - intel_hdmi_common_i2c_instance_t* - Pointer to the hdmi I2C instance
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi_common_i2c_clear_isr(intel_hdmi_common_i2c_instance_t* instance);

void intel_hdmi_common_i2c_burst_read16_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t* reg, uint8_t burst_size, uint8_t* data);
void intel_hdmi_common_i2c_burst_write16_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t* reg, uint8_t burst_size, uint8_t* data);

#ifdef __cplusplus
}
#endif /* __cplusplus */
