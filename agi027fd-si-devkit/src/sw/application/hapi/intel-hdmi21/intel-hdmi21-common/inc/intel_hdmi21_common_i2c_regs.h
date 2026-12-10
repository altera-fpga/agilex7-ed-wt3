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
//! @brief The HDMI 2.1 common I2C register defintions
//!
//! @file intel_hdmi21_common_i2c_regs.h
//!
//--------------------------------------------------------------------------

#pragma once

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define INTEL_HDMI_COMMON_I2C_TFR_CMD (0)                   //!< I2c Transfer command register
#define INTEL_HDMI_COMMON_I2C_RX_DATA (1)                   //!< I2c Rx Data
#define INTEL_HDMI_COMMON_I2C_CTRL (2)                      //!< I2c Transfer Control register
#define INTEL_HDMI_COMMON_I2C_ISER (3)                      //!< I2c ISER register
#define INTEL_HDMI_COMMON_I2C_ISR (4)                       //!< I2c Interrupt service register
#define INTEL_HDMI_COMMON_I2C_STATUS (5)                    //!< I2c Status register
#define INTEL_HDMI_COMMON_I2C_TFR_CMD_FIFO_LEVEL (6)        //!< I2c Transfer command Fifi level register
#define INTEL_HDMI_COMMON_I2C_RX_DATA_FIFO_LEVEL (7)
#define INTEL_HDMI_COMMON_I2C_SCL_LOW            (8)
#define INTEL_HDMI_COMMON_I2C_SCL_HIGH           (9)
#define INTEL_HDMI_COMMON_I2C_SDA_HOLD           (10)

#define INTEL_HDMI_COMMON_I2C_WRITE_FLAG         (0)
#define INTEL_HDMI_COMMON_I2C_READ_FLAG          (1)
#define INTEL_HDMI_COMMON_I2C_STOP_FLAG          (1 << 8)
#define INTEL_HDMI_COMMON_I2C_START_FLAG         (1 << 9)
#define INTEL_HDMI_COMMON_I2C_STATUS_BUSY_BIT    (1)

#ifdef __cplusplus
}
#endif /* __cplusplus */
