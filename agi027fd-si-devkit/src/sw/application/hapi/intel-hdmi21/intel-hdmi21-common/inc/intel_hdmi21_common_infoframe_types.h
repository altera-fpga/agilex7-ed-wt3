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
//! @brief Defintions of HDMI 2.1 info frame types
//!
//! @file intel_hdmi21_common_infoframe_types.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

	//----------------------------------------------------------------------
	//!
	//! @brief intel_hdmi_video_format - Typedef enum for hdmi video format
	//!
	//----------------------------------------------------------------------
	typedef enum intel_hdmi_video_format
	{
		intel_hdmi_video_format_no_info = 0,
		intel_hdmi_video_format_extended_resolution = 1,
		intel_hdmi_video_format_3d = 2
	} intel_hdmi_video_format_t;

	//----------------------------------------------------------------------
	//!
	//! @brief intel_hdmi_video_structure_3d - Typedef enum for video structure 3D
	//!
	//----------------------------------------------------------------------
	typedef enum intel_hdmi_video_structure_3d
	{
		intel_hdmi_video_structure_3d_frame_packing = 0,
		intel_hdmi_video_structure_3d_top_bottom = 6,
		intel_hdmi_video_structure_3d_side_by_side = 8
	} intel_hdmi_video_structure_3d_t;

	//----------------------------------------------------------------------
	//!
	//! @brief intel_hdmi_extended_data_3d - Typedef enum for extended data 3D
	//!
	//----------------------------------------------------------------------
	typedef enum intel_hdmi_extended_data_3d
	{
		intel_hdmi_extended_data_3d_horizontal = 0,
		intel_hdmio_extended_data_3d_left_odd_right_odd = 4,
		intel_hdmi_extended_data_3d_left_odd_right_even = 5,
		intel_hdmi_extended_data_3d_left_even_right_odd = 6,
		intel_hdmi_extended_data_3d_left_even_right_even = 7
	} intel_hdmi_extended_data_3d_t;

	//----------------------------------------------------------------------
	//!
	//! @brief intel_hdmi_user_packet_mode - Typedef enum for the user packet mode
	//!
	//----------------------------------------------------------------------
	typedef enum intel_hdmi_user_packet_mode
	{
		intel_hdmi_user_packet_mode_once_every_frame = 0,
		intel_hdmi_user_packet_mode_once_only = 1,
	} intel_hdmi_user_packet_mode_t;

	//----------------------------------------------------------------------
	//!
	//! @brief intel_hdmi_user_packet_data - Typedef struct for user packet data
	//!
	//----------------------------------------------------------------------
    typedef struct intel_hdmi_user_packet_data
    {
		uint8_t header[3];
		uint8_t data[27];
	} intel_hdmi_user_packet_data_t;

    //----------------------------------------------------------------------
    //!
    //! @brief intel_hdmi_h14_3d_data - Typedef struct for h14 3d data
    //!
    //----------------------------------------------------------------------
    typedef struct intel_hdmi_h14_3d_data
	{
		intel_hdmi_video_structure_3d_t structure_3d;
		intel_hdmi_extended_data_3d_t extended_data;

	} intel_hdmi_h14_3d_data_t;

    //----------------------------------------------------------------------
    //!
    //! @brief intel_hdmi_vsif_union - Typedef union for vsif union
    //!
    //----------------------------------------------------------------------
    typedef union intel_hdmi_vsif_union
	{
		intel_hdmi_h14_3d_data_t data_3d;
		uint8_t hdmi_vic;
	} intel_hdmi_vsif_union_t;

    //----------------------------------------------------------------------
    //!
    //! @brief intel_hdmi_vsif_data - Typedef struct for the Rx CVI config
    //!
    //----------------------------------------------------------------------
    typedef struct intel_hdmi_vsif_data
	{
		intel_hdmi_video_format_t format;
		intel_hdmi_vsif_union_t data;

	} intel_hdmi_vsif_data_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */
