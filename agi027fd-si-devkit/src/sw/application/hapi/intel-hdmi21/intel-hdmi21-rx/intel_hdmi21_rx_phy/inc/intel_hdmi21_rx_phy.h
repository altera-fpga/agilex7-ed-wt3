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
//! @brief The HDMI 2.1 RX PHY defintions
//!
//! @file intel_hdmi21_rx_phy.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "intel_hdmi21_rx_phy_io.h"

#ifdef __cplusplus
extern "C" {
#endif

// RX PHY Register
#define INTEL_HDMI21_RX_PHY_RECONFIG_STATUS_CONTROL   (0)
#define INTEL_HDMI21_RX_PHY_STATUS_CONTROL            (1)
#define INTEL_HDMI21_RX_PHY_PLL_STATUS                (2)
#define INTEL_HDMI21_RX_PHY_NIOS_CONTROL 			  (3)
#define INTEL_HDMI21_RX_PHY_TMDS_STATUS               (4)

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_phy_instance - Typedef for the Rx Phy Instance info
//!
//----------------------------------------------------------------------
typedef struct intel_hdmi21_rx_phy_instance
{
	intel_hdmi21_rx_phy_base_t base;
} intel_hdmi21_rx_phy_instance_t;

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_phy_init - Intialise the RX Phy
//!
//! @param[in] instance - intel_hdmi21_rx_phy_instance_t* -pointer to the RX phy instance
//! @param[in] base - intel_hdmi21_rx_phy_base_t - pointer to the RX phy base 
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_phy_init(intel_hdmi21_rx_phy_instance_t* instance, intel_hdmi21_rx_phy_base_t base);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_phy_reset - Reset the Rx Phy NIOS control bit
//!
//! @param[in] instance - intel_hdmi21_rx_phy_instance_t* - pointer to the RX phy instance
//! @param[in] enable - uint8_t - The state to reset the NIOS control bit to
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_phy_reset(intel_hdmi21_rx_phy_instance_t* instance, uint8_t enable);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_phy_get_tmds_freq - Get the RX Phy TMDS frequency
//!
//! @param[in] instance - intel_hdmi21_rx_phy_instance_t* - pointer to the RX phy instance
//! @param[out] freq - uint32_t* - The returned rx frequency
//! @param[out] valid - bool* - If the frequency return is valid
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_phy_get_tmds_freq(intel_hdmi21_rx_phy_instance_t* instance, uint32_t* freq, bool* valid);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_phy_get_pll_status - Get the RX Phy PLL status
//!
//! @param[in] instance - intel_hdmi21_rx_phy_instance_t* - pointer to the RX phy instance
//!
//! @return uint8_t - The value of the pll status register
//!					or intel_hdmi_invalid_instance if failed
//!
//----------------------------------------------------------------------
uint8_t intel_hdmi21_rx_phy_get_pll_status(intel_hdmi21_rx_phy_instance_t* instance);
uint8_t intel_hdmi21_rx_phy_get_5v_status(intel_hdmi21_rx_phy_instance_t* instance);

#ifdef __cplusplus
}
#endif
