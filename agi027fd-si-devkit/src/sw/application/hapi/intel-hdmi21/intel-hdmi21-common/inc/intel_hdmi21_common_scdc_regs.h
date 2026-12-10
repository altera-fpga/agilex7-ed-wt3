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
//! @brief HDMI 2.1 common scdc register definitions
//!
//! @file intel_hdmi21_common_scdc_regs.h
//!
//--------------------------------------------------------------------------

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define INTEL_HDMI_COMMON_SCDC_SINK_VER              (0x01)
#define INTEL_HDMI_COMMON_SCDC_SOURCE_VER            (0x02)

#define INTEL_HDMI_COMMON_SCDC_UPDATE_0              (0x10)
#define INTEL_HDMI_COMMON_SCDC_UPDATE_1              (0x11)

#define INTEL_HDMI_COMMON_SCDC_TMDS_CONFIG           (0x20)
#define INTEL_HDMI_COMMON_SCDC_SCRAMBLER_STATUS      (0x21)
#define INTEL_HDMI_COMMON_SCDC_CONFIG_0              (0x30)
#define INTEL_HDMI_COMMON_SCDC_CONFIG_1              (0x31)
#define INTEL_HDMI_COMMON_SCDC_TEST_CONFIG           (0x35)

#define INTEL_HDMI_COMMON_SCDC_STATUS_FLAG_0         (0x40)
#define INTEL_HDMI_COMMON_SCDC_STATUS_FLAG_1         (0x41)
#define INTEL_HDMI_COMMON_SCDC_STATUS_FLAG_2         (0x42)

#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_0_L      (0x50)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_0_H      (0x51)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_1_L      (0x52)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_1_H      (0x53)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_2_L      (0x54)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_2_H      (0x55)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_CHECKSUM (0x56)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_3_L      (0x57)
#define INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_3_H      (0x58)
#define INTEL_HDMI_COMMON_SCDC_ERROR_COUNT_L         (0x59)
#define INTEL_HDMI_COMMON_SCDC_ERROR_COUNT_H         (0x5A)

#define INTEL_HDMI_COMMON_SCDC_TEST_CONFIG_0         (0xC0)

#define INTEL_HDMI_COMMON_SCDC_IEEE_OUI_2            (0xD0)
#define INTEL_HDMI_COMMON_SCDC_IEEE_OUI_1            (0xD1)
#define INTEL_HDMI_COMMON_SCDC_IEEE_OUI_0            (0xD2)

#ifdef __cplusplus
}
#endif

