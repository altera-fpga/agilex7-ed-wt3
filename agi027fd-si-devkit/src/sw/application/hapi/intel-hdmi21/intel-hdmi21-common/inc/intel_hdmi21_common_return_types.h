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
//! @brief HDMI 2.1 return value types
//!
//! @file intel_hdmi21_common_return_types.h
//!
//--------------------------------------------------------------------------

#pragma once

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

	typedef enum intel_hdmi_common_return_type
	{
		intel_hdmi_success = 0, /*!< The request was successful */
		intel_hdmi_invalid_instance  = -1,
		intel_hdmi_invalid_arguments = -2,
		intel_hdmi_timeout           = -3,
		intel_hdmi_unknown           = -4,
	} intel_hdmi_common_return_type_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */
