/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#ifndef __HDMI_REDRIVER_H
#define __HDMI_REDRIVER_H

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#include "intel_hdmi21_common_i2c.h"

//#define HDMI_REDRIVER_ENABLE_DEBUG_PRINT

#ifdef HDMI_REDRIVER_ENABLE_DEBUG_PRINT
   #define HDMI_REDRIVER_DEBUG_PRINTF printf
#else
   #define HDMI_REDRIVER_DEBUG_PRINTF if (0) printf
#endif

void hdmi_redriver_init(intel_hdmi_common_i2c_instance_t* instance);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __HDMI_REDRIVER_H */
