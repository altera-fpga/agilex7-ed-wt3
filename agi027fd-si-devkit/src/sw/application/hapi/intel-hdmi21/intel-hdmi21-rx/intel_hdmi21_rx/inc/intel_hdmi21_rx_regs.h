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
//! @brief The HDMI 2.1 RX register defintions
//!
//! @file intel_hdmi21_rx_regs.h
//!
//--------------------------------------------------------------------------

#pragma once

// Register offsets (in 32bit words) from start of address space
#define INTEL_HDMI_RX_STATUS            (INTEL_HDMI_RX_REG_OFFSET+1)
#define INTEL_HDMI_RX_IRQ_STATUS        (INTEL_HDMI_RX_REG_OFFSET+2)
#define INTEL_HDMI_RX_IRQ_MASK          (INTEL_HDMI_RX_REG_OFFSET+3)
#define INTEL_HDMI_RX_HOTPLUG           (INTEL_HDMI_RX_REG_OFFSET+4)
#define INTEL_HDMI_RX_LINK_MODE         (INTEL_HDMI_RX_REG_OFFSET+5)
#define INTEL_HDMI_RX_VIDEO_COLOR       (INTEL_HDMI_RX_REG_OFFSET+6)
#define INTEL_HDMI_RX_VIDEO_FORMAT      (INTEL_HDMI_RX_REG_OFFSET+7)
#define INTEL_HDMI_RX_VIDEO_ACTIVE      (INTEL_HDMI_RX_REG_OFFSET+8)
#define INTEL_HDMI_RX_VIDEO_FRONT       (INTEL_HDMI_RX_REG_OFFSET+9)
#define INTEL_HDMI_RX_VIDEO_SYNC        (INTEL_HDMI_RX_REG_OFFSET+10)
#define INTEL_HDMI_RX_VIDEO_BACK        (INTEL_HDMI_RX_REG_OFFSET+11)

#define INTEL_HDMI_RX_AVI_PCKT_DATA0    (INTEL_HDMI_RX_REG_OFFSET+12)
#define INTEL_HDMI_RX_AVI_PCKT_DATA1    (INTEL_HDMI_RX_REG_OFFSET+13)
#define INTEL_HDMI_RX_AVI_PCKT_DATA2    (INTEL_HDMI_RX_REG_OFFSET+14)
#define INTEL_HDMI_RX_AVI_PCKT_DATA3    (INTEL_HDMI_RX_REG_OFFSET+15)

#define INTEL_HDMI_RX_USR_PCKT_FILTER   (INTEL_HDMI_RX_REG_OFFSET+16)
#define INTEL_HDMI_RX_USR_BUF_STATUS    (INTEL_HDMI_RX_REG_OFFSET+17)
#define INTEL_HDMI_RX_USR_BUF_LEVEL     (INTEL_HDMI_RX_REG_OFFSET+18)
#define INTEL_HDMI_RX_USR_BUF_DATA      (INTEL_HDMI_RX_REG_OFFSET+19)

#define INTEL_HDMI_RX_AUX_PCKT_FILTER   (INTEL_HDMI_RX_REG_OFFSET+20)

#define INTEL_HDMI_RX_AI_PCKT_DATA0     (INTEL_HDMI_RX_REG_OFFSET+33)
#define INTEL_HDMI_RX_AI_PCKT_DATA1     (INTEL_HDMI_RX_REG_OFFSET+34)

#define INTEL_HDMI_RX_AM_PCKT_DATA0     (INTEL_HDMI_RX_REG_OFFSET+37)
#define INTEL_HDMI_RX_AM_PCKT_DATA1     (INTEL_HDMI_RX_REG_OFFSET+38)
#define INTEL_HDMI_RX_AM_PCKT_DATA2     (INTEL_HDMI_RX_REG_OFFSET+39)
#define INTEL_HDMI_RX_AM_PCKT_DATA3     (INTEL_HDMI_RX_REG_OFFSET+40)
#define INTEL_HDMI_RX_AM_PCKT_DATA4     (INTEL_HDMI_RX_REG_OFFSET+41)
#define INTEL_HDMI_RX_AM_PCKT_DATA5     (INTEL_HDMI_RX_REG_OFFSET+42)
#define INTEL_HDMI_RX_AM_PCKT_DATA6     (INTEL_HDMI_RX_REG_OFFSET+43)

#define INTEL_HDMI_RX_VSI_PCKT_DATA0    (INTEL_HDMI_RX_REG_OFFSET+44)
#define INTEL_HDMI_RX_VSI_PCKT_DATA1    (INTEL_HDMI_RX_REG_OFFSET+45)

#define INTEL_HDMI_RX_SCDC_FRL_STATUS   (INTEL_HDMI_RX_REG_OFFSET+46)
#define INTEL_HDMI_RX_SCDC_FRL_CONTROL  (INTEL_HDMI_RX_REG_OFFSET+47)

// Status register bit definitions
#define INTEL_HDMI_RX_STATUS_CABLE_DETECT_OFST     (0)
#define INTEL_HDMI_RX_STATUS_CABLE_DETECT_MSK      (0x01)

#define INTEL_HDMI_RX_STATUS_RX_LOCKED_OFST        (1)
#define INTEL_HDMI_RX_STATUS_RX_LOCKED_MSK         (0x01)

#define INTEL_HDMI_RX_STATUS_VID_LOCKED_OFST       (2)
#define INTEL_HDMI_RX_STATUS_VID_LOCKED_MSK        (0x01)

#define INTEL_HDMI_RX_STATUS_TMDS_RATIO_OFST       (3)
#define INTEL_HDMI_RX_STATUS_TMDS_RATIO_MSK        (0x01)

#define INTEL_HDMI_RX_STATUS_SCRAMBLER_ENABLE_OFST (4)
#define INTEL_HDMI_RX_STATUS_SCRAMBLER_ENABLE_MSK  (0x01)

#define INTEL_HDMI_RX_STATUS_AV_MUTED_OFST         (5)
#define INTEL_HDMI_RX_STATUS_AV_MUTED_MSK          (0x01)

#define INTEL_HDMI_RX_STATUS_LTS_STATE_OFST        (6)
#define INTEL_HDMI_RX_STATUS_LTS_STATE_MSK         (0x07)

// IRQ Status/Mask Bit Definitions
#define INTEL_HDMI_RX_IRQ_CABLE_DETECT_BIT         (1<<0)
#define INTEL_HDMI_RX_IRQ_TIMING_LOCKED_BIT        (1<<2)
#define INTEL_HDMI_RX_IRQ_TMDS_RATIO_BIT           (1<<3)
#define INTEL_HDMI_RX_IRQ_AV_MUTED_BIT             (1<<5)
#define INTEL_HDMI_RX_IRQ_BUFFER_FULL_BIT          (1<<6)
#define INTEL_HDMI_RX_IRQ_COLOR_DEPTH_BIT          (1<<11)
#define INTEL_HDMI_RX_IRQ_AVI_INFOFRAME_BIT        (1<<12)

// Hotplug Register Bit Definitions
#define INTEL_HDMI_RX_HOTPLUG_DETECT_BIT            (1 << 0)
#define INTEL_HDMI_RX_HOTPLUG_INVERT_BIT            (1 << 8)
#define INTEL_HDMI_RX_CABLE_DET_INVERT_BIT          (1 << 9)

// HDMI Link Mode Register Bit Definitions
#define INTEL_HDMI_RX_LINK_MODE_DVI_BIT         (1<<0)

// HDMI Video Color Register Bit Definitions
#define INTEL_HDMI_RX_COLOR_ENCODING_OFST       (0)
#define INTEL_HDMI_RX_COLOR_ENCODING_MSK        (0x07)

#define INTEL_HDMI_RX_COLOR_DEPTH_OFST          (4)
#define INTEL_HDMI_RX_COLOR_DEPTH_MSK           (0x0F)

// HDMI Video Color Register Bit Definitions
#define INTEL_HDMI_RX_VIDEO_FORMAT_OFST         (0)
#define INTEL_HDMI_RX_VIDEO_FORMAT_MSK          (0x01)

// HDMI Video Active Register Bit Definitions
#define INTEL_HDMI_RX_VIDEO_ACTIVE_HOR_OFST     (0)
#define INTEL_HDMI_RX_VIDEO_ACTIVE_HOR_MSK      (0xFFFF)

#define INTEL_HDMI_RX_VIDEO_ACTIVE_VER_OFST     (16)
#define INTEL_HDMI_RX_VIDEO_ACTIVE_VER_MSK      (0xFFFF)

// HDMI Video Front Porch Register Bit Definitions
#define INTEL_HDMI_RX_VIDEO_HOR_FRONT_OFST      (0)
#define INTEL_HDMI_RX_VIDEO_HOR_FRONT_MSK       (0x1FFF)

#define INTEL_HDMI_RX_VIDEO_VER_FRONT_A_OFST    (16)
#define INTEL_HDMI_RX_VIDEO_VER_FRONT_A_MSK     (0xFF)

#define INTEL_HDMI_RX_VIDEO_VER_FRONT_B_OFST    (24)
#define INTEL_HDMI_RX_VIDEO_VER_FRONT_B_MSK     (0xFF)

// HDMI Video Sync Register Bit Definitions
#define INTEL_HDMI_RX_VIDEO_H_SYNC_OFST         (0)
#define INTEL_HDMI_RX_VIDEO_H_SYNC_MSK          (0x1FFF)

#define INTEL_HDMI_RX_VIDEO_H_SYNC_POL_OFST     (15)
#define INTEL_HDMI_RX_VIDEO_H_SYNC_POL_MSK      (0x01)

#define INTEL_HDMI_RX_VIDEO_V_SYNC_A_OFST       (16)
#define INTEL_HDMI_RX_VIDEO_V_SYNC_A_MSK        (0x7F)

#define INTEL_HDMI_RX_VIDEO_V_SYNC_B_OFST       (24)
#define INTEL_HDMI_RX_VIDEO_V_SYNC_B_MSK        (0x7F)

#define INTEL_HDMI_RX_VIDEO_V_SYNC_POL_OFST     (31)
#define INTEL_HDMI_RX_VIDEO_V_SYNC_POL_MSK      (0x01)

// HDMI Video Back Porch Register Bit Definitions
#define INTEL_HDMI_RX_VIDEO_HOR_BACK_OFST      (0)
#define INTEL_HDMI_RX_VIDEO_HOR_BACK_MSK       (0x1FFF)

#define INTEL_HDMI_RX_VIDEO_VER_BACK_A_OFST    (16)
#define INTEL_HDMI_RX_VIDEO_VER_BACK_A_MSK     (0xFF)

#define INTEL_HDMI_RX_VIDEO_VER_BACK_B_OFST    (24)
#define INTEL_HDMI_RX_VIDEO_VER_BACK_B_MSK     (0xFF)

// AVI Packet Data (0-3) Register Bit Definitions
#define INTEL_HDMI_RX_AVI_PKT_PB_MSK           (0x0FF)

#define INTEL_HDMI_RX_AVI_PKT_PB0_OFST         (0)
#define INTEL_HDMI_RX_AVI_PKT_PB1_OFST         (8)
#define INTEL_HDMI_RX_AVI_PKT_PB2_OFST         (16)
#define INTEL_HDMI_RX_AVI_PKT_PB3_OFST         (24)

#define INTEL_HDMI_RX_AVI_PKT_PB4_OFST         (0)
#define INTEL_HDMI_RX_AVI_PKT_PB5_OFST         (8)
#define INTEL_HDMI_RX_AVI_PKT_PB6_OFST         (16)
#define INTEL_HDMI_RX_AVI_PKT_PB7_OFST         (24)

#define INTEL_HDMI_RX_AVI_PKT_PB8_OFST         (0)
#define INTEL_HDMI_RX_AVI_PKT_PB9_OFST         (8)
#define INTEL_HDMI_RX_AVI_PKT_PB10_OFST        (16)
#define INTEL_HDMI_RX_AVI_PKT_PB11_OFST        (24)

#define INTEL_HDMI_RX_AVI_PKT_PB12_OFST        (0)
#define INTEL_HDMI_RX_AVI_PKT_PB13_OFST        (8)
#define INTEL_HDMI_RX_AVI_PKT_PB14_OFST        (16)

// AVI Packet filter Register Bit Defitions
// TODO: Bit definitions

// User Buffer Status Register Bit Definitions
#define INTEL_HDMI_RX_USR_BUF_VALID_BIT         (1<<0)
#define INTEL_HDMI_RX_USR_BUF_LAST_BIT          (1<<1)
#define INTEL_HDMI_RX_USR_BUF_EMPTY_BIT         (1<<2)
#define INTEL_HDMI_RX_USR_BUF_FULL_BIT          (1<<3)
#define INTEL_HDMI_RX_USR_BUF_FLUSH_BIT         (1<<4)

// User Buffer Level Register Bit Definitions
#define INTEL_HDMI_RX_USR_BUF_LEVEL_OFST        (0)
#define INTEL_HDMI_RX_USR_BUF_LEVEL_MSK         (0xFFFFFFFF)

// User Buffer Data Register Bit Definitions
#define INTEL_HDMI_RX_USR_BUF_DATA_OFST         (0)
#define INTEL_HDMI_RX_USR_BUF_DATA_MSK          (0xFFFFFFFF)

// AUX Packet filter Register Bit Definitions
// TODO: Bit definitions

// Audio Infoframe (AI) Packet Data (0-1) Data Register Bit Definitions
#define INTEL_HDMI_RX_AI_PKT_DATA_OFST          (0)
#define INTEL_HDMI_RX_AI_PKT_DATA_MSK           (0xFFFFFFFF)

// Audio Metadata (AM) Packet Data 0 Register Bit Definitions
// Header bytes
#define INTEL_HDMI_RX_AM_PKT_DATA_HB0_OFST      (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_HB1_OFST      (8)
#define INTEL_HDMI_RX_AM_PKT_DATA_HB2_OFST      (16)

#define INTEL_HDMI_RX_AM_PKT_DATA_PB0_OFST      (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB1_OFST      (8)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB2_OFST      (16)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB3_OFST      (24)

#define INTEL_HDMI_RX_AM_PKT_DATA_PB4_OFST      (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB5_OFST      (8)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB6_OFST      (16)

#define INTEL_HDMI_RX_AM_PKT_DATA_PB7_OFST      (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB8_OFST      (8)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB9_OFST      (16)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB10_OFST     (24)

#define INTEL_HDMI_RX_AM_PKT_DATA_PB11_OFST     (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB12_OFST     (8)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB13_OFST     (16)

#define INTEL_HDMI_RX_AM_PKT_DATA_PB14_OFST     (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB15_OFST     (8)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB16_OFST     (16)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB17_OFST     (24)

#define INTEL_HDMI_RX_AM_PKT_DATA_PB18_OFST     (0)
#define INTEL_HDMI_RX_AM_PKT_DATA_PB19_OFST     (8)

// Vendor Specific InfoFrame (VSI) Packet Data Register Bit Definitions
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB0_OFST     (0)
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB1_OFST     (8)
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB2_OFST     (16)
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB3_OFST     (24)

#define INTEL_HDMI_RX_VSI_PKT_DATA_PB4_OFST     (0)
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB5_OFST     (8)
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB6_OFST     (16)
#define INTEL_HDMI_RX_VSI_PKT_DATA_PB7_OFST     (24)

// SCDC Control Reg Definitions
#define INTEL_HDMI_RX_SCDC_FRL_CONTROL_FLT_READY_OFST   (0)
#define INTEL_HDMI_RX_SCDC_FRL_CONTROL_FLT_READY_MSK    (0x01)

#define INTEL_HDMI_RX_SCDC_FRL_CONTROL_SRC_TST_CFG_OFST (8)
#define INTEL_HDMI_RX_SCDC_FRL_CONTROL_SRC_TST_CFG_MSK  (0xFF)

#define INTEL_HDMI_RX_SCDC_FRL_CONTROL_FRL_LTP_REQ_OFST (16)
#define INTEL_HDMI_RX_SCDC_FRL_CONTROL_FRL_LTP_REQ_MSK  (0xFFFF)

// SCDC Status Reg Definitions
#define INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_LOCKED_OFST  (0)
#define INTEL_HDMI_RX_SCDC_FRL_STATUS_FLT_LOCKED_MSK   (0xF)

#define INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_RATE_OFST    (4)
#define INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_RATE_MSK     (0xF)

#define INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_FFE_LVL_OFST (8)
#define INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_FFE_LVL_MSK  (0xF)


// EDID RAM Access
#define INTEL_HDMI_RX_EDID_RAM_ACCESS_CONTROL      (INTEL_HDMI_EDID_RAM_ACCESS_OFFSET+0)
#define INTEL_HDMI_RX_EDID_RAM_ACCESS_ENABLE       (1<<0)

