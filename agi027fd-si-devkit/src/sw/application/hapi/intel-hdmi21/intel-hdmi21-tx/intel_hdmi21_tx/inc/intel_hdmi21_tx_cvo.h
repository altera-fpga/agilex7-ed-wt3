/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "intel_hdmi21_tx_cvo_io.h"

#ifndef __INTEL_HDMI21_TX_CVO_H__
#define __INTEL_HDMI21_TX_CVO_H__

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

//#define TXCVO_ENABLE_DEBUG_PRINT

#ifdef TXCVO_ENABLE_DEBUG_PRINT
   #define TXCVO_DEBUG_PRINTF printf
#else
   #define TXCVO_DEBUG_PRINTF if (0) printf
#endif

// NOTE: CVO is ClockedVideoOutput

enum CVOModeXControlBit {
    CVO_INTERLACED_OUTPUT      = 0,
    CVO_SEQUENTIAL_OUTPUT      = 1,
};

typedef struct cvo_params
{
    bool interlaced;
    bool sequential;
    unsigned int sample_count;
    unsigned int f0_line_count;
    unsigned int f1_line_count;
    unsigned int h_front_porch;
    unsigned int h_sync_length;
    unsigned int h_blanking;
    unsigned int v_front_porch;
    unsigned int v_sync_length;
    unsigned int v_blanking;
    unsigned int f0_v_front_porch;
    unsigned int f0_v_sync_length;
    unsigned int f0_v_blanking;
    unsigned int active_picture_line;
    unsigned int f0_v_rising;
    unsigned int field_rising;
    unsigned int field_falling;
    unsigned int ancillary_line;
    unsigned int f0_ancillary_line;
    bool h_sync_polarity;
    bool v_sync_polarity;
} cvo_params_t;

typedef struct intel_hdmi21_tx_cvo_instance
{
    intel_hdmi21_tx_cvo_base_t base;
} intel_hdmi21_tx_cvo_instance_t;

//----------------------------------------------------------------------
//! @brief Initialise a Clocked Video Output  instance
//!        Initialization function for a VVP CVO instance.
//!        Attempts to initialize the fields of the CVO and its base core
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_cvo_instance_t to initialize
//! @param[in]    base, the accessor for the core (on Nios this is a pointer to the base address of the core)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!
//! @remarks      On returning a non-zero error code the instance will not be initialized and
//!               cannot be used further by the application using this driver
//----------------------------------------------------------------------
int intel_hdmi21_tx_cvo_init(intel_hdmi21_tx_cvo_instance_t *instance, intel_hdmi21_tx_cvo_base_t base);

//----------------------------------------------------------------------
//! @brief         Set the CVO output mode
//!
//! @param[in]     instance pointer to the intel_hdmi21_rx_cvi_instance_t
//! @param[in]     bank_sel The tx bank
//! @param[in]     cvo_params the CVO configuration parameters
//! @param[in]     vid_std the video standard to be output
//! @param[in]     sof_sample the sof sample value
//! @param[in]     sof_line the sof line value
//! @param[in]     vco_clk_div the vco clock divider
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_cvo_set_output_mode(intel_hdmi21_tx_cvo_instance_t *instance, unsigned int bank_sel, const cvo_params_t *cvo_params,
                                        unsigned int vid_std, unsigned int sof_sample, unsigned int sof_line, unsigned int vco_clk_div);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // __INTEL_HDMI21_TX_CVO_H__
