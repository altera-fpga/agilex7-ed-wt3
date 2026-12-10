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
//! @brief The implementation of the HDMI 2.1 CVI 
//!
//! @file intel_hdmi21_rx_cvi.c
//!
//--------------------------------------------------------------------------

#include <unistd.h>
#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_rx_io.h"
#include "intel_hdmi21_rx_cvi.h"
#include "intel_hdmi21_rx_cvi_regs.h"

static uint32_t   cvi_read_status (intel_hdmi21_rx_cvi_instance_t* instance)
{
    return cvi_read_reg(instance ,INTEL_CV2AXI_STATUS_REG);
}

static bool   cvi_read_status_bit (intel_hdmi21_rx_cvi_instance_t* instance, unsigned int bit)
{
    return cvi_read_reg(instance ,INTEL_CV2AXI_STATUS_REG) & (1 << bit);
}

// PUBLIC FUNCTIONS
int intel_hdmi21_rx_cvi_init(intel_hdmi21_rx_cvi_instance_t* instance, intel_hdmi21_rx_cvi_base_t base)
{
   	if(instance == NULL)
  		return intel_hdmi_invalid_instance;

    instance->base = base;
    return intel_hdmi_success;
}
    
bool  intel_hdmi21_rx_cvi_is_interlaced(intel_hdmi21_rx_cvi_instance_t* instance) {
    return   cvi_read_status_bit(instance, CVI_INTERLACED);
}

bool  intel_hdmi21_rx_cvi_is_input_width_stable(intel_hdmi21_rx_cvi_instance_t* instance) {
    return   cvi_read_status_bit(instance, CVI_STABLE_INPUT_WIDTH);
}

bool  intel_hdmi21_rx_cvi_is_overflowed(intel_hdmi21_rx_cvi_instance_t* instance) {
    return   cvi_read_status_bit(instance, CVI_OVERFLOW);
}

bool  intel_hdmi21_rx_cvi_is_valid_resolution(intel_hdmi21_rx_cvi_instance_t* instance) {
    return   cvi_read_status_bit(instance, CVI_VALID_RESOLUTION);
}

bool  intel_hdmi21_rx_cvi_is_locked(intel_hdmi21_rx_cvi_instance_t* instance) {
    return   cvi_read_status_bit(instance, CVI_VIDEO_LOCKED);
}

bool  intel_hdmi21_rx_cvi_is_stream_stable(intel_hdmi21_rx_cvi_instance_t* instance) {
    unsigned int mask = (1 << CVI_VIDEO_LOCKED) | (1 << CVI_STABLE_INPUT_WIDTH) | (1 << CVI_VALID_RESOLUTION);
    return ((  cvi_read_status(instance) & mask) == mask);
}

bool  intel_hdmi21_rx_cvi_is_picture_drop(intel_hdmi21_rx_cvi_instance_t* instance) {
    return   cvi_read_status_bit(instance, CVI_VIDEO_PICTURE_DROP);
}

unsigned int  intel_hdmi21_rx_cvi_get_fifo_used_words(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_USED_WORDS);
}

unsigned int  intel_hdmi21_rx_cvi_get_active_sample_count(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_ACTIVE_SAMPLE_COUNT);
}

unsigned int  intel_hdmi21_rx_cvi_get_active_line_count_f0(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_ACTIVE_LINE_COUNT_F0);
}

unsigned int  intel_hdmi21_rx_cvi_get_active_line_count_f1(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_ACTIVE_LINE_COUNT_F1);
}

unsigned int  intel_hdmi21_rx_cvi_get_total_sample_count(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_TOTAL_SAMPLE_COUNT);
}

unsigned int  intel_hdmi21_rx_cvi_get_total_line_count_f0(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_TOTAL_LINE_COUNT_F0);
}

unsigned int  intel_hdmi21_rx_cvi_get_total_line_count_f1(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_TOTAL_LINE_COUNT_F1);
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_standard(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_VID_STANDARD);
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_framerate(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_VID_FRAME_RATE) & 0xFF;
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_active_channels(intel_hdmi21_rx_cvi_instance_t* instance) {
    return (cvi_read_reg(instance,  INTEL_CV2AXI_VID_FRAME_RATE) >> 16 ) & 0xFF;
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_frequency_lock(intel_hdmi21_rx_cvi_instance_t* instance) {
    return (cvi_read_reg(instance,  INTEL_CV2AXI_VID_FREQUENCY) >> 30) & 0x1;
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_frequency_1001_mode(intel_hdmi21_rx_cvi_instance_t* instance) {
    return (cvi_read_reg(instance,  INTEL_CV2AXI_VID_FREQUENCY) >> 31) & 0x1;
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_frequency(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_VID_FREQUENCY) & 0x3FFFFFFF;
}

unsigned int  intel_hdmi21_rx_cvi_get_vid_full_raster_pixles(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_VID_FULL_RASTER_PIXELS);
}

unsigned int  intel_hdmi21_rx_cvi_get_color_space(intel_hdmi21_rx_cvi_instance_t* instance) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_COLOR_PATTERN) & 0x1;
}

unsigned int  intel_hdmi21_rx_cvi_get_chroma_sub_sampling(intel_hdmi21_rx_cvi_instance_t* instance) {
    return (cvi_read_reg(instance,  INTEL_CV2AXI_COLOR_PATTERN) >> 7) & 0x7;
}

unsigned int  intel_hdmi21_rx_cvi_get_bit_width(intel_hdmi21_rx_cvi_instance_t* instance) {
    return (cvi_read_reg(instance,  INTEL_CV2AXI_COLOR_PATTERN) >> 10) & 0x1F;
}

unsigned int  intel_hdmi21_rx_cvi_get_ancillary_packet_sample(intel_hdmi21_rx_cvi_instance_t* instance, unsigned int sample) {
    return cvi_read_reg(instance,  INTEL_CV2AXI_ANCILLARY_PACKET + sample);
}

unsigned int  intel_hdmi21_rx_cvi_get_picture_drop_count(intel_hdmi21_rx_cvi_instance_t* instance) {
    return (  cvi_read_status(instance) >> CVI_VIDEO_PICTURE_DROP) & 0x7F;
}

void  intel_hdmi21_rx_cvi_clear_overflow_flag(intel_hdmi21_rx_cvi_instance_t* instance) {
    cvi_write_reg(instance,  INTEL_CV2AXI_STATUS_REG, 1 << CVI_OVERFLOW);
}

void  intel_hdmi21_rx_cvi_clear_picture_drop_flag(intel_hdmi21_rx_cvi_instance_t* instance) {
    cvi_write_reg(instance,  INTEL_CV2AXI_STATUS_REG, 1 << CVI_VIDEO_PICTURE_DROP);
}

void  intel_hdmi21_rx_cvi_start(intel_hdmi21_rx_cvi_instance_t* instance) {
    unsigned int control_reg = cvi_read_reg(instance,  INTEL_CV2AXI_CONTROL_REG);
    cvi_write_reg(instance,  INTEL_CV2AXI_CONTROL_REG, control_reg | 1);
}

void  intel_hdmi21_rx_cvi_stop(intel_hdmi21_rx_cvi_instance_t* instance) {
    unsigned int control_reg = cvi_read_reg(instance,  INTEL_CV2AXI_CONTROL_REG);
    cvi_write_reg(instance,  INTEL_CV2AXI_CONTROL_REG, control_reg & ~1);
}

//eof
