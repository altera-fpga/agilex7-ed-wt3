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
//! @brief The HDMI 2.1 RX CVI register defintions
//!
//! @file intel_hdmi21_rx_cvi_regs.h
//!
//--------------------------------------------------------------------------

#pragma once

#include "intel_hdmi21_rx.h"

#define INTEL_CV2AXI_STATUS_REG                   (INTEL_HDMI_CVI_OFFSET + 0x50)//RO
#define INTEL_CV2AXI_USED_WORDS                   (INTEL_HDMI_CVI_OFFSET + 0x51)
#define INTEL_CV2AXI_ACTIVE_SAMPLE_COUNT          (INTEL_HDMI_CVI_OFFSET + 0x52)
#define INTEL_CV2AXI_ACTIVE_LINE_COUNT_F0         (INTEL_HDMI_CVI_OFFSET + 0x53)
#define INTEL_CV2AXI_ACTIVE_LINE_COUNT_F1         (INTEL_HDMI_CVI_OFFSET + 0x54)
#define INTEL_CV2AXI_TOTAL_SAMPLE_COUNT           (INTEL_HDMI_CVI_OFFSET + 0x55)
#define INTEL_CV2AXI_TOTAL_LINE_COUNT_F0          (INTEL_HDMI_CVI_OFFSET + 0x56)
#define INTEL_CV2AXI_TOTAL_LINE_COUNT_F1          (INTEL_HDMI_CVI_OFFSET + 0x57)
#define INTEL_CV2AXI_VID_STANDARD                 (INTEL_HDMI_CVI_OFFSET + 0x58)
#define INTEL_CV2AXI_VID_FRAME_RATE               (INTEL_HDMI_CVI_OFFSET + 0x59)
#define INTEL_CV2AXI_VID_FREQUENCY                (INTEL_HDMI_CVI_OFFSET + 0x5a)
#define INTEL_CV2AXI_VID_FULL_RASTER_PIXELS       (INTEL_HDMI_CVI_OFFSET + 0x5b)
#define INTEL_CV2AXI_COLOR_PATTERN                (INTEL_HDMI_CVI_OFFSET + 0x5c)
#define INTEL_CV2AXI_ANCILLARY_PACKET             (INTEL_HDMI_CVI_OFFSET + 0x5e)
#define INTEL_CV2AXI_CONTROL_REG                  (INTEL_HDMI_CVI_OFFSET + 0x50+15+1+4) //RW
#define INTEL_CV2AXI_INTERRUPT_REG                (INTEL_HDMI_CVI_OFFSET + 0x50+15+1+2) //RW


//----------------------------------------------------------------------
//! Each bit in the CVI Control register enables/disables a different
//! feature of the core.These are the addresses of each bit (indexed from 0)
//!
//! STATUS_UPDATE interrupt:
//! Fires whenever there is a change to the REGISTER_STATUS register
//!
//! END_OF_FIELD_FRAME interrupt:
//! If the Qsys synchronization settings are set to "Any field first", the EOF
//! interrupt is triggered on the falling edge of the vsync.
//! If the Qsys synchronization settings are set to "F1 first", the EOF
//! interrupt is triggered on the falling edge of the F1 vsync.
//! If the Qsys synchronization settings are set to "F0 first", the EOF
//! interrupt is triggered on the falling edge of the F0 vsync.
//! You can use this interrupt to trigger the reading of the ancillary packets
//! from the control interface before the packets are overwritten by the next
//! frame.
//!
//----------------------------------------------------------------------

enum CVIControlBit {
    // Interrupts:
    CVI_IRQ_STATUS_UPDATE      = 1,
    CVI_IRQ_END_OF_FIELD_FRAME = 2,
};

//----------------------------------------------------------------------
//! Each bit in the status register has a different meaning. These are the
//! addresses of each bit (indexed from 0)
//----------------------------------------------------------------------

enum CVIStatusBit {
    CVI_PRODUCING_DATA         = 0,
    // Bits 1-6 are reserved
    CVI_INTERLACED             = 7,
    CVI_STABLE_INPUT_WIDTH     = 8,
    CVI_OVERFLOW               = 9,
    CVI_VALID_RESOLUTION       = 10,
    CVI_VIDEO_LOCKED           = 11,
    CVI_VIDEO_CLIPPING         = 12,
    CVI_VIDEO_PADDING          = 13,
    CVI_VIDEO_PICTURE_DROP     = 14,
};

