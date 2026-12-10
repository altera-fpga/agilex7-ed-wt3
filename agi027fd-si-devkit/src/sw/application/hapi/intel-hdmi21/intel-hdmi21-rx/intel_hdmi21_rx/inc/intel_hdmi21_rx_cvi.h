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
//! @brief The HDMI 2.1 RX CVI defintions
//!
//! @file intel_hdmi21_rx_cvi.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "intel_hdmi21_common_video_types.h"
#include "intel_hdmi21_rx_cvi_io.h"


#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_config - Typedef struct for the Rx CVI config
//!
//----------------------------------------------------------------------
typedef struct intel_hdmi21_rx_cvi_config
{
    int32_t x;
    int32_t y;
    bool interlace;
    intel_hdmi_color_space_t color_space;
    intel_hdmi_color_depth_t color_depth;
} intel_hdmi21_rx_cvi_config_t;

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_instance - Typedef struct for the Rx CVI Instance info
//!
//----------------------------------------------------------------------
typedef struct intel_hdmi21_rx_cvi_instance
{
    intel_hdmi21_rx_cvi_base_t base;
} intel_hdmi21_rx_cvi_instance_t;

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_init - Initialization function for a VVP CVI instance.
//!                                  Attempts to initialize the fields of the CVI and its base core
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in] base - intel_hdmi21_rx_cvi_base_t - the accessor for the core (on Nios this is a pointer to the base address of
//! the core)
//!
//! @return int - 0 success
//!             - 1 if the vendor id of the core is not the IntelFPGA vendor ID (0x6AF7).
//!             - 2 if the product id of the core is not the CVI product id (0x0165)
//! @remarks      On returning a non-zero error code the instance will not be initialized and
//!               cannot be used further by the application using this driver
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_cvi_init(intel_hdmi21_rx_cvi_instance_t* instance, intel_hdmi21_rx_cvi_base_t base);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_debug_enabled - Get debug status of IP core
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - The result of calling intel_hdmi21_rx_cvi_get_debug_enabled
//! @retval true - can read(debug) register values
//! @retval false - can NOT read(debug) register values
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_get_debug_enabled(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_interlaced - Read the status register and check the CVI_INTERLACED
//! bit
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the interlaced bit in the status register
//! @retval true - The stream is interlaced
//! @retval false - The stram is not interlaced
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_interlaced(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_input_width_stable - Read the status register and check the
//! CVI_STABLE_INPUT_WIDTH bit
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the stable_width bit in the status register
//! @retval true - The input width is stable
//! @retval false - The input width is not stable
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_input_width_stable(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_overflowed - Read the status register and check the CVI_OVERFLOW
//! bit
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the (sticky) overflow bit in the status register
//! @retval true -The overflow bit is set
//! @retval false - The overflow bit is not set
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_overflowed(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_valid_resolution - Read the status register and check the
//! CVI_VALID_RESOLUTION bit
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return  bool - result of reading the valid_resolution bit in the status register
//! @retval true - The cvi is reporting a valid resolution
//! @retval false - The cvi is not reporting a valid resolution
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_valid_resolution(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_locked - Read the status register and check the CVI_VIDEO_LOCKED
//! bit
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the video_locked bit in the status register
//! @retval true - The video is locked
//! @retval false - The video is not locked
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_locked(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_stream_stable - Read the status register and check the
//!                                                 CVI_VIDEO_LOCKED,CVI_STABLE_INPUT_WIDTH 
//!                                                 and CVI_VALID_RESOLUTION bits
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return true if all the three bits are set (video_locked && stable_width && valid_resolution)
//! @retval true - The stream is stable
//! @retval false - The stream is not stable
//!
//! @post    bool - Unfortunately, this may not be enough to guarantee that the stream is "stable".
//! So
//!                  multiple calls over successive frames may be necessary
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_stream_stable(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_is_picture_drop - Read the status register and check the CVI_VIDEO_PICTURE_DROP bit
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the (sticky) picture drop bit in the status register
//! @retval true - The picture drop bit is set
//! @retval false - The picture drop bit is not set
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_cvi_is_picture_drop(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_fifo_used_words - Returns the used words level of the input FIFO. 
//!                                                 Used in conjunction with the total depth of the input 
//!                                                 FIFO will give you the percentage of the FIFO that
//!                                                 is filled with data.
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - The value of the (sticky) picture drop bit in the status register
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_fifo_used_words(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_active_sample_count - Read the value for the active sample count
//! register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the detected sample count of the video streams (excluding blanking)
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_active_sample_count(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_active_line_count_f0 - Read the value for the F0 active line
//! count register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the detected line count of the video streams F0 field (excluding
//! blanking)
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_active_line_count_f0(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_active_line_count_f1 - Read the value for the F1 active line
//! count register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the detected line count of the video streams F1 field (excluding
//! blanking)
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_active_line_count_f1(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_total_sample_count - Read the value for the total sample count
//! register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the detected sample count of the video streams (including blanking)
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_total_sample_count(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_total_line_count_f0 - Read the value for the total F0 line count
//! register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the detected line count of the video streams F0 field (including
//! blanking)
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_total_line_count_f0(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_total_line_count_f1 - Read the value for the total F1 line count
//! register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the detected line count of the video streams F1 field (including
//! blanking)
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_total_line_count_f1(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_standard - Read the value for the video standard
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int -  the video standard
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_vid_standard(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_framerate - Read the value for the total video framerate
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return  unsigned int - the video frame rate
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_vid_framerate(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_active_channels - Read the value for the active video
//! channels
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - Get the number of active video channels
//!
//----------------------------------------------------------------------
unsigned int  intel_hdmi21_rx_cvi_get_vid_active_channels(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_frequency_lock - Read if the video frequency is locked
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - Get if the video frequency is stable/locked
//!
//----------------------------------------------------------------------
unsigned int  intel_hdmi21_rx_cvi_get_vid_frequency_lock(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_frequency_1001_mode - Read if the video frequency
//! is in 1.001 mode
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - Get if the video frequency is in 1 or 1.001 mode
//!
//----------------------------------------------------------------------
unsigned int  intel_hdmi21_rx_cvi_get_vid_frequency_1001_mode(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_frequency - Read the value for the video frequency
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the video frequency
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_vid_frequency(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_vid_full_raster_pixles - Read the value for the number of pixels in the full
//! raster
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the video full raster pixels
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_vid_full_raster_pixles(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_color_space - Read the value for video color space
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the 1-bit code of the color space
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_color_space(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_chroma_sub_sampling - Read the value for chroma sub sampling
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the 3-bit code of the chroma sub sample
//!
//----------------------------------------------------------------------
unsigned int  intel_hdmi21_rx_cvi_get_chroma_sub_sampling(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_bit_width - Read the value for the video bit width
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - the 8-bit code of the value driven on the vid_bit_width input.
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_bit_width(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_ancillary_packet_sample - Read the ancillary packet sample
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in] sample - unsigned int - the sample
//!
//! @return unsigned int - Selected sample of the ancillary packet
//!
//! @pre      0 <= sample < ancillary packet mem depth
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_ancillary_packet_sample(intel_hdmi21_rx_cvi_instance_t* instance, unsigned int sample);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_get_picture_drop_count - Read the value for the picture drop count
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return unsigned int - Give the picture drop count. When picture drop sticky bit is asserted,
//!                     this drop count provides the number of frame/field dropped at the input.
//!                     Count resets when you clear the picture drop sticky bit.
//!                     Counter is at bits 15-21 of the Status Register.
//!
//----------------------------------------------------------------------
unsigned int intel_hdmi21_rx_cvi_get_picture_drop_count(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_clear_overflow_flag - Reset the overflow sticky bit to 0.
//!                                          When overflow of the input FIFO is detected, 
//!                                          the overflow bit will be asserted and stay asserted 
//!                                          until reset using this method. The CVI is one of the 
//!                                          unusual core allowing writes to the status register
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_cvi_clear_overflow_flag(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_clear_picture_drop_flag - Reset the picture drop sticky bit to 0. Reset the picture drop counter
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_cvi_clear_picture_drop_flag(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_start - Start the CVI 
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_cvi_start(intel_hdmi21_rx_cvi_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_cvi_stop - Stop the CVI
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_cvi_stop(intel_hdmi21_rx_cvi_instance_t* instance);

#ifdef __cplusplus
}
#endif /* __cplusplus */

