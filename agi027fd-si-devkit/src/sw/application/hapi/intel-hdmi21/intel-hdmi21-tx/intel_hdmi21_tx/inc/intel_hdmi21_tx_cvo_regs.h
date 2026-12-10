/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#ifndef __INTEL_AXI2CV_REGS_H__
#define __INTEL_AXI2CV_REGS_H__

#include "intel_hdmi21_tx.h"

#define INTEL_AXI2CV_STATUS_REG                       (INTEL_HDMI_CVO_OFFSET + 0x50) //RO
#define INTEL_AXI2CV_VIDEO_MODE_MATCH                 (INTEL_HDMI_CVO_OFFSET + 0x51) //RW
#define INTEL_AXI2CV_CONTROL_REG                      (INTEL_HDMI_CVO_OFFSET + 0x52) //RW
#define INTEL_AXI2CV_BANK_SELECT                      (INTEL_HDMI_CVO_OFFSET + 0x53) //RW
#define INTEL_AXI2CV_MODEX_CONTROL                    (INTEL_HDMI_CVO_OFFSET + 0x54) //RW
#define INTEL_AXI2CV_MODEX_SAMPLE_COUNT               (INTEL_HDMI_CVO_OFFSET + 0x55) //RW
#define INTEL_AXI2CV_MODEX_F0_LINE_COUNT              (INTEL_HDMI_CVO_OFFSET + 0x56) //RW
#define INTEL_AXI2CV_MODEX_F1_LINE_COUNT              (INTEL_HDMI_CVO_OFFSET + 0x57) //RW
#define INTEL_AXI2CV_MODEX_HORIZONTAL_FRONT_PORCH     (INTEL_HDMI_CVO_OFFSET + 0x58) //RW
#define INTEL_AXI2CV_MODEX_HORIZONTAL_SYNC_LENGTH     (INTEL_HDMI_CVO_OFFSET + 0x59) //RW
#define INTEL_AXI2CV_MODEX_HORIZONTAL_BLANKING        (INTEL_HDMI_CVO_OFFSET + 0x5A) //RW
#define INTEL_AXI2CV_MODEX_VERTICAL_FRONT_PORCH       (INTEL_HDMI_CVO_OFFSET + 0x5B) //RW
#define INTEL_AXI2CV_MODEX_VERTICAL_SYNC_LENGTH       (INTEL_HDMI_CVO_OFFSET + 0x5C) //RW
#define INTEL_AXI2CV_MODEX_VERTICAL_BLANKING          (INTEL_HDMI_CVO_OFFSET + 0x5D) //RW
#define INTEL_AXI2CV_MODEX_F0_VERTICAL_FRONT_PORCH    (INTEL_HDMI_CVO_OFFSET + 0x5E) //RW
#define INTEL_AXI2CV_MODEX_F0_VERTICAL_SYNC_LENGTH    (INTEL_HDMI_CVO_OFFSET + 0x5F) //RW
#define INTEL_AXI2CV_MODEX_F0_VERTICAL_BLANKING       (INTEL_HDMI_CVO_OFFSET + 0x60) //RW
#define INTEL_AXI2CV_MODEX_ACTIVE_PICTURE_LINE        (INTEL_HDMI_CVO_OFFSET + 0x61) //RW
#define INTEL_AXI2CV_MODEX_F0_VERTICAL_RISING         (INTEL_HDMI_CVO_OFFSET + 0x62) //RW
#define INTEL_AXI2CV_MODEX_FIELD_RISING               (INTEL_HDMI_CVO_OFFSET + 0x63) //RW
#define INTEL_AXI2CV_MODEX_FIELD_FALLING              (INTEL_HDMI_CVO_OFFSET + 0x64) //RW
#define INTEL_AXI2CV_MODEX_STANDARD                   (INTEL_HDMI_CVO_OFFSET + 0x65) //RW
#define INTEL_AXI2CV_MODEX_SOF_SAMPLE                 (INTEL_HDMI_CVO_OFFSET + 0x66) //RW
#define INTEL_AXI2CV_MODEX_SOF_LINE                   (INTEL_HDMI_CVO_OFFSET + 0x67) //RW
#define INTEL_AXI2CV_MODEX_VCO_CLK_DIVIDER            (INTEL_HDMI_CVO_OFFSET + 0x68) //RW
#define INTEL_AXI2CV_MODEX_ANCILLARY_LINE             (INTEL_HDMI_CVO_OFFSET + 0x69) //RW
#define INTEL_AXI2CV_MODEX_F0_ANCILLARY_LINE          (INTEL_HDMI_CVO_OFFSET + 0x6A) //RW
#define INTEL_AXI2CV_MODEX_HSYNC_POLARITY             (INTEL_HDMI_CVO_OFFSET + 0x6B) //RW
#define INTEL_AXI2CV_MODEX_VSYNC_POLARITY             (INTEL_HDMI_CVO_OFFSET + 0x6C) //RW
#define INTEL_AXI2CV_MODEX_VALID                      (INTEL_HDMI_CVO_OFFSET + 0x6D) //RW

#endif // __INTEL_AXI2CV_REGS_H__
