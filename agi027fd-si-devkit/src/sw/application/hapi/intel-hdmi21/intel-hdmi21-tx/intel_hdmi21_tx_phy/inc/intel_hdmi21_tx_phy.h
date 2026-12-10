/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#ifndef _INTEL_HDMI21_TX_PHY_H_
#define _INTEL_HDMI21_TX_PHY_H_

#include <stdint.h>
#include <stdbool.h>

#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_tx_phy_io.h"

#ifdef __cplusplus
extern "C" {
#endif

// TX PHY Register
#define INTEL_HDMI21_TX_PHY_RECONFIG_STATUS_CONTROL   (0)
#define INTEL_HDMI21_TX_PHY_STATUS_CONTROL            (1)
#define INTEL_HDMI21_TX_PHY_PLL_STATUS                (2)
#define INTEL_HDMI21_TX_PHY_NIOS_CONTROL              (3)
#define INTEL_HDMI21_TX_PHY_TMDS_STATUS               (4)

typedef struct intel_hdmi21_tx_phy_instance
{
	intel_hdmi21_tx_phy_base_t base;
} intel_hdmi21_tx_phy_instance_t;

int  intel_hdmi21_tx_phy_init(intel_hdmi21_tx_phy_instance_t* instance, intel_hdmi21_tx_phy_base_t base);
int  intel_hdmi21_tx_phy_xcvr_pll_reset(intel_hdmi21_tx_phy_instance_t* instance, uint8_t reset);
bool intel_hdmi21_tx_phy_ready(intel_hdmi21_tx_phy_instance_t* instance);
int  intel_hdmi21_tx_phy_set_tmds_freq(intel_hdmi21_tx_phy_instance_t* instance, uint32_t freq);
uint8_t intel_hdmi21_tx_phy_get_pll_status(intel_hdmi21_tx_phy_instance_t* instance);


#ifdef __cplusplus
}
#endif

#endif /* _INTEL_HDMI21_TX_PHY_H_ */