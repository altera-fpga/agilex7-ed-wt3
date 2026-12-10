/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "HapiRegisterAccess.h"

typedef void* intel_hdmi21_tx_cvo_base_t; 

#define cvo_read_reg(instance, x) HapiReadRegister((instance->base), (x) )
#define cvo_write_reg(instance, x,y) HapiWriteRegister((instance->base), (x), (y))

#ifdef __cplusplus
}
#endif /* __cplusplus */


