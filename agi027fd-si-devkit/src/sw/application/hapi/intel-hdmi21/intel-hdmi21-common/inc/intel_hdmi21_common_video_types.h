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
//! @brief HDMI 2.1 common video type definitions
//!
//! @file intel_hdmi21_common_video_types.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi_color_space - typedef enum for the storing the color spac info for the HDMI 2.1
//! Rx Instance
//!
//--------------------------------------------------------------------------
typedef enum intel_hdmi_color_space
{
    intel_hdmi_color_space_rgb444 = 0,
    intel_hdmi_color_space_yuv422,
    intel_hdmi_color_space_yuv444,
    intel_hdmi_color_space_yuv420
} intel_hdmi_color_space_t;

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi_color_depth - typedef enum for the storing the color depth info for the
//! HDMI 2.1 Rx Instance
//!
//--------------------------------------------------------------------------
typedef enum intel_hdmi_color_depth
{
    intel_hdmi_color_depth_bpc_8 = 8,
    intel_hdmi_color_depth_bpc_10 = 10,
    intel_hdmi_color_depth_bpc_12 = 12,
    intel_hdmi_color_depth_bpc_16 = 16,
    intel_hdmi_color_depth_bpc_number_supported = 4,
    intel_hdmi_color_depth_bpc_unknown
} intel_hdmi_color_depth_t;

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi_standard - typedef struct for the storing the standard for the
//! HDMI 2.1 Rx Instance
//!
//--------------------------------------------------------------------------
typedef struct intel_hdmi_standard
{
    uint8_t is_valid;
    uint8_t progressive;
    uint32_t active_x;
    uint32_t active_y;
    uint32_t active_y1;
    uint32_t active_y2;
    uint32_t full_x;
    uint32_t full_y;
    uint32_t centi_rate;
    intel_hdmi_color_depth_t color_depth;
    intel_hdmi_color_space_t color_space;
    uint8_t full_range;
	} intel_hdmi_standard_t;

    //--------------------------------------------------------------------------
    //!
    //! @brief intel_hdmi_tmds_ratio - typedef enum for the storing the TMDS timing info for the HDMI 2.1
    //! Rx Instance
    //!
    //--------------------------------------------------------------------------
    typedef enum intel_hdmi_tmds_ratio
	{
		intel_hdmi_tmds_ratio_one_over_10 = 0,
		intel_hdmi_tmds_ratio_one_over_40
	} intel_hdmi_tmds_ratio_t;

    //--------------------------------------------------------------------------
    //!
    //! @brief intel_hdmi_timings - typedef struct for the storing the timing info for the HDMI 2.1
    //! Rx Instance
    //!
    //--------------------------------------------------------------------------
    typedef struct intel_hdmi_timings
	{
		uint8_t interlaced;
		uint16_t h_active;
		uint16_t v_active;
		uint16_t h_front;
		uint8_t v_front_a;
		uint8_t v_front_b;
		uint16_t h_sync;
		uint8_t h_polarity;
		uint8_t v_sync_a;
		uint8_t v_sync_b;
		uint8_t v_polarity;
		uint16_t h_back;
		uint8_t v_back_a;
		uint8_t v_back_b;
	} intel_hdmi_timings_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */
