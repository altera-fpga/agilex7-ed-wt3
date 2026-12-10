/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <unistd.h>
#include <stdbool.h>
#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_tx_phy.h"

#include <stdio.h>

#define INTEL_HDMI21_TX_PHY_TMDS_FREQ_MASK  (0x00FFFFFF)
#define INTEL_HDMI21_TX_PHY_TMDS_FREQ_OFST  (0)

#define INTEL_HDMI21_TX_PHY_TMDS_FREQ_VALID_BIT (1<<24)

enum SI5338_CLK_FREQ {
    CLK_3_375,
    CLK_9_281,
    CLK_18_5625,
    CLK_37_125,
    CLK_74_25,
    CLK_148_5,
    CLK_297
} ;

int intel_hdmi21_tx_phy_init(intel_hdmi21_tx_phy_instance_t* instance, intel_hdmi21_tx_phy_base_t base)
{
   	if(instance == NULL)
		return intel_hdmi_invalid_instance;
	instance->base = base;
	return intel_hdmi_success;
}

int intel_hdmi21_tx_phy_xcvr_pll_reset(intel_hdmi21_tx_phy_instance_t* instance, uint8_t reset)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    tx_phy_write_reg(instance, INTEL_HDMI21_TX_PHY_NIOS_CONTROL, reset & 1);

	return intel_hdmi_success;
}

bool intel_hdmi21_tx_phy_ready(intel_hdmi21_tx_phy_instance_t* instance)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    return (tx_phy_read_reg(instance, INTEL_HDMI21_TX_PHY_STATUS_CONTROL) == 0 ? false : true);
}

int intel_hdmi21_tx_phy_get_tmds_freq(intel_hdmi21_tx_phy_instance_t* instance, uint32_t* freq, bool* valid)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if(freq == NULL || valid == NULL)
		return intel_hdmi_invalid_arguments;

	uint32_t regval =  tx_phy_read_reg(instance, INTEL_HDMI21_TX_PHY_TMDS_STATUS);
	*freq = (regval >> INTEL_HDMI21_TX_PHY_TMDS_FREQ_OFST) & INTEL_HDMI21_TX_PHY_TMDS_FREQ_MASK;
	*valid = (regval & INTEL_HDMI21_TX_PHY_TMDS_FREQ_VALID_BIT) ? true : false;
	return intel_hdmi_success;
}

int intel_hdmi21_tx_phy_set_tmds_freq(intel_hdmi21_tx_phy_instance_t* instance, uint32_t freq)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

	uint32_t regval =  freq & INTEL_HDMI21_TX_PHY_TMDS_FREQ_MASK; //mask the freq value with the 24bit TX TMDS FREQ
	regval =  freq | 0x01000000; //add in TMDS Valid on the bit 24
	tx_phy_write_reg(instance, INTEL_HDMI21_TX_PHY_TMDS_STATUS, regval);
	return intel_hdmi_success;
}

uint8_t intel_hdmi21_tx_phy_get_pll_status(intel_hdmi21_tx_phy_instance_t* instance)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	return  (uint8_t)(tx_phy_read_reg(instance, INTEL_HDMI21_TX_PHY_PLL_STATUS) & 0x3);
}

