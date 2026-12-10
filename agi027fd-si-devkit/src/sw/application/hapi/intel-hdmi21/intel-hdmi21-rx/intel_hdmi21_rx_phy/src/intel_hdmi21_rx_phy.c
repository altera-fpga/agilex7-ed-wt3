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
//! @brief HDMI 2.1 Rx Phy interface
//!
//! @file intel_hdmi21_rx_phy.c
//!
//--------------------------------------------------------------------------

#include <unistd.h>
#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_rx_phy.h"

#define INTEL_HDMI21_RX_PHY_TMDS_FREQ_MASK  (0x00FFFFFF)
#define INTEL_HDMI21_RX_PHY_TMDS_FREQ_OFST  (0)

#define INTEL_HDMI21_RX_PHY_TMDS_FREQ_VALID_BIT (1<<24)

int intel_hdmi21_rx_phy_init(intel_hdmi21_rx_phy_instance_t* instance, intel_hdmi21_rx_phy_base_t base)
{
   	if(instance == NULL)
		return intel_hdmi_invalid_instance;
	instance->base = base;
	return intel_hdmi_success;
}

int intel_hdmi21_rx_phy_reset(intel_hdmi21_rx_phy_instance_t* instance, uint8_t enable)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    rx_phy_write_reg(instance, INTEL_HDMI21_RX_PHY_NIOS_CONTROL, enable ? 1 : 0);
	return intel_hdmi_success;
}

int intel_hdmi21_rx_phy_get_tmds_freq(intel_hdmi21_rx_phy_instance_t* instance, uint32_t* freq, bool* valid)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if(freq == NULL || valid == NULL)
		return intel_hdmi_invalid_arguments;

	uint32_t regval =  rx_phy_read_reg(instance, INTEL_HDMI21_RX_PHY_TMDS_STATUS);
	*freq = (regval >> INTEL_HDMI21_RX_PHY_TMDS_FREQ_OFST) & INTEL_HDMI21_RX_PHY_TMDS_FREQ_MASK;
	*valid = (regval & INTEL_HDMI21_RX_PHY_TMDS_FREQ_VALID_BIT) ? true : false;
	return intel_hdmi_success;
}

uint8_t intel_hdmi21_rx_phy_get_pll_status(intel_hdmi21_rx_phy_instance_t* instance)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	return  (uint8_t)(rx_phy_read_reg(instance, INTEL_HDMI21_RX_PHY_PLL_STATUS) & 0x3);
}

uint8_t intel_hdmi21_rx_phy_get_5v_status(intel_hdmi21_rx_phy_instance_t* instance)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	return  (uint8_t)((rx_phy_read_reg(instance, INTEL_HDMI21_RX_PHY_STATUS_CONTROL) & 0x2)>>1);
}


