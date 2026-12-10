/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#ifndef __INTEL_HDMI_TX_EDID_H__
#define __INTEL_HDMI_TX_EDID_H__

#include <stdint.h>
#include "intel_hdmi21_tx.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

typedef struct
{
    char      sinkName[14];
    uint32_t  max_frl_rate;
    uint32_t  max_tmds_char_rate;

    bool      scdc_present;
    bool      y444_supported;
    bool      y422_supported;
}
intel_hdmi_sink_format_support_t;

//-- Return codes from checker function
#define EDID_ERROR_INVALID_BLK0_HEADER     (0x10001)
#define EDID_ERROR_VERSION_NOT_V1_3        (0x10002)
#define EDID_ERROR_BLK0_CHECKSUM_FAIL      (0x10003)

#define EDID_ERROR_EXT_BLK_NOT_CEA         (0x10004)
#define EDID_ERROR_EXT_BLK_NOT_V3          (0x10005)
#define EDID_ERROR_EXT_BLK_CHECKSUM_FAIL   (0x10006)

//----------------------------------------------------------------------
//! @brief          Get the EDID sink status
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[out]   edid_header_valid - set to non-zero if edid header with valid checksum can be read from sink
//! @param[out]   edid_size - set to size of edid data when edid_headewr_valid is non-zero
//! 
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//! 		      intel_hdmi_invalid_arguments argument pointer is NULL
//----------------------------------------------------------------------
int intel_hdmi21_tx_edid_get_sink_status(intel_hdmi21_tx_instance_t* instance, uint8_t* edid_header_valid, uint32_t* edid_size);

//----------------------------------------------------------------------
//! @brief Get sink data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[out]   edid_data pointer to edid_data
//! @param[in]    edid_data_size size of above structure
//! @param[out]   valid set to non-zero if returned data is valid
//! @param[out]   edid_size set to size of edid data when valid is non-zero
//!
//! @return     intel_hdmi_success           if successful
//!             intel_hdmi_invalid_instance invalid instance parameter
//!             intel_hdmi_invalid_arguments argument pointer is NULL
//----------------------------------------------------------------------
int intel_hdmi21_tx_edid_get_sink_data(intel_hdmi21_tx_instance_t *instance, uint8_t *edid_data, uint32_t edid_data_size, uint8_t *valid, uint32_t *edid_size);

//----------------------------------------------------------------------
//! @brief Get TX sink support parameters from the supplied EDID data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    edid_data
//! @param[out]   format_support pointer to  intel_hdmi_resolution_support
//!
//! @return     intel_hdmi_success           if successful
//!             intel_hdmi_invalid_instance invalid instance parameter
//!             intel_hdmi_invalid_arguments edid_data is invalid
//----------------------------------------------------------------------
int intel_hdmi21_tx_edid_get_sink_support(intel_hdmi21_tx_instance_t *instance, const uint8_t *edid_data, intel_hdmi_sink_format_support_t *format_support);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __INTEL_HDMI_TX_EDID_H__ */
