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
//! @brief The HDMI 2.1 RX class defintions
//!
//! @file intel_hdmi21_rx.h
//!
//--------------------------------------------------------------------------

#pragma once

#include <unistd.h>
#include "intel_hdmi21_common_video_types.h"
#include "intel_hdmi21_rx_io.h"
#include "intel_hdmi21_rx_cvi.h"
#include "intel_hdmi21_rx_phy.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

// Offsets from start of HDMI IP address space in 32bit words
#define INTEL_HDMI_EDID_RAM_OFFSET 			(0x0000) //!< EDID offset from HDMI base
#define INTEL_HDMI_CVI_OFFSET 				(0x0100) //!< CVI offset from HDMI base
#define INTEL_HDMI_EDID_RAM_ACCESS_OFFSET   (0x0200) //!< EDID RAM access offset from HDMI base
#define INTEL_HDMI_RX_HDCP_OFFSET           (0x0300) //!< HDCP offset from HDMI base
#define INTEL_HDMI_RX_REG_OFFSET 			(0x0400) //!< RX Reg offset from HDMI base

// PIO_OUT1_BASE
#define PO_RX_EDID_RAM_ACCESS_OFFSET 0
#define PO_RX_EDID_RAM_ACCESS_WIDTH 1
#define PO_RX_HDMI_LOCKED_OFFSET 1
#define PO_RX_HDMI_LOCKED_WIDTH 1
#define PO_RX_VID_LOCK_OFFSET 2
#define PO_RX_VID_LOCK_WIDTH 1
#define PO_RX_TBCR_OFFSET 3
#define PO_RX_TBCR_WIDTH 1
#define PO_RX_SCRAMBLER_EN_OFFSET 4
#define PO_RX_SCRAMBLER_EN_WIDTH 1
#define PO_RX_GCP_OFFSET 5
#define PO_RX_GCP_WIDTH 6
#define PO_RX_FRL_RATE_OFFSET 11
#define PO_RX_FRL_RATE_WIDTH 4
#define PO_RX_FRL_LOCKED_OFFSET 15
#define PO_RX_FRL_LOCKED_WIDTH 4

// bit definitions for P1cket Filter
#define USR_PKCT_FILTER_AUDIO_CLOCK_REGEN   (1 << 1)
#define USR_PKCT_FILTER_AUDIO_SAMPLE        (1 << 2)
#define USR_PKCT_FILTER_GCP                 (1 << 3)
#define USR_PKCT_FILTER_ACP                 (1 << 4)
#define USR_PKCT_FILTER_ISRC1               (1 << 5)
#define USR_PKCT_FILTER_ISCRC2              (1 << 6)
#define USR_PKCT_FILTER_ONE_BIT_AUDIO       (1 << 7)
#define USR_PKCT_FILTER_DST_AUDIO           (1 << 8)
#define USR_PKCT_FILTER_HBR                 (1 << 9)
#define USR_PKCT_FILTER_GAMUT               (1 << 10)
#define USR_PKCT_FILTER_3D_AUDIO            (1 << 11)
#define USR_PKCT_FILTER_3D_ONE_BIT_AUDIO    (1 << 12)
#define USR_PKCT_FILTER_3D_AUDIO_METADATA   (1 << 13)
#define USR_PKCT_FILTER_MULTI_STREAM_AUDIO  (1 << 14)
#define USR_PKCT_FILTER_ONE_BIT_MS_AUDIO    (1 << 15)
#define USR_PKCT_FILTER_VSI                 (1 << 17)
#define USR_PKCT_FILTER_AVI                 (1 << 18)
#define USR_PKCT_FILTER_SOURCE_DESCRIPTOR   (1 << 19)
#define USR_PKCT_FILTER_AUDIO_INFOFRAME     (1 << 20)
#define USR_PKCT_FILTER_MPEG_INFOFRAME      (1 << 21)    
#define USR_PKCT_FILTER_HDR                 (1 << 23)

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_status - The typedef for the storing instance info for the HDMI 2.1 Rx status class
//!
//--------------------------------------------------------------------------
typedef struct intel_hdmi21_rx_status
{
	uint8_t cable_detected;
	uint8_t rx_locked;
	uint8_t video_locked;
	uint8_t scrambling_enabled;
	intel_hdmi_tmds_ratio_t tmds_ratio;
	uint8_t video_input_locked;
	uint8_t av_muted;
	uint8_t lts_state;
	uint8_t frl_rate;
} intel_hdmi21_rx_status_t;

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_instance - The typedef for the storing instance info for the HDMI 2.1 RxClass
//!
//--------------------------------------------------------------------------
typedef struct intel_hdmi21_rx_instance
{
	intel_hdmi21_rx_base_t base;
	intel_hdmi21_rx_cvi_instance_t cvi;
	intel_hdmi21_rx_phy_instance_t* phy;
} intel_hdmi21_rx_instance_t;

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_init - Initialise HDMI 2.1 RX instance
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in] base - intel_hdmi21_rx_base_t - base address of HDMI RX IP
//! @param[in] phy_instance - intel_hdmi21_rx_phy_instance_t*
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_init(intel_hdmi21_rx_instance_t* instance, intel_hdmi21_rx_base_t base,
                         intel_hdmi21_rx_phy_instance_t* phy_instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_set_edid_ram_data - Set EDID RAM data
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in] edid_data - const uint8_t* - pointer to EDID array
//! @param[in] edid_data_size - uint32_t - edid_size size of EDID array (256 expected)
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_set_edid_ram_data (intel_hdmi21_rx_instance_t* instance, const uint8_t* edid_data, uint32_t edid_data_size);

//----------------------------------------------------------------------
//!
//!  @brief intel_hdmi21_rx_get_timings - Get timing parameters
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out] timings - intel_hdmi_timings_t* - pointer to timing parameter structure
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_timings(intel_hdmi21_rx_instance_t* instance,
                                intel_hdmi_timings_t* timings);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_status - Get HDMI status
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out] rx_status - intel_hdmi21_rx_status_t* - pointer to intel_hdmi21_rx_status_t
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_status(intel_hdmi21_rx_instance_t* instance, intel_hdmi21_rx_status_t* rx_status);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_hotplug - Set value of Hotplug Detect signal
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in] hpd - uint32_t - (1 - set, 0 clear)
//!				hpd can optionally have the additional bits set :
//! 			INTEL_HDMI_RX_HOTPLUG_INVERT_BIT
//!				INTEL_HDMI_RX_CABLE_DET_INVERT_BIT
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_hotplug(intel_hdmi21_rx_instance_t* instance, uint32_t hpd);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_dvi_mode - Get DVI Mode
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return int - The state of the DVI mode
//! @retval 0 - HDMI Mode
//! @retval 1 - DVI Mode
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_dvi_mode (intel_hdmi21_rx_instance_t *instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_color_information - Get Color Information
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out] color_depth type intel_hdmi_color_depth_t
//! @param[out] color_space type intel_hdmi_color_space_t
//! @param[out] full_range type uint8_t
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_color_information(intel_hdmi21_rx_instance_t* instance, intel_hdmi_color_depth_t* color_depth, intel_hdmi_color_space_t* color_space, uint8_t *full_range);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_core_get_vic - Get Video Format Information Code
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return uint8_t - Rx Core VIC code
//!
//----------------------------------------------------------------------
uint8_t intel_hdmi21_rx_core_get_vic(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_avi_pckt_data - Read AVI Packet Data
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   avi_pckt_data, pointer to buffer for AVI packet minimum size 15 byte
//!				 Note buffer will overflow if undersized
//!				 bytes 0 - 14  : AVI Packet
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_avi_pckt_data (intel_hdmi21_rx_instance_t* instance, uint32_t* avi_pckt_data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_config_usr_pckt_filter - Configure User (Memory Mapped) packet filter
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in]    bitmask, Bitmask consisting of USR_PKCT_FILTER_* options combined
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_config_usr_pckt_filter(intel_hdmi21_rx_instance_t* instance, uint32_t bitmask);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buf_valid - Test if User Packet Buffer contains data
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the buffer valid bit
//! @retval true - The buffer contains data
//! @retval false - The buffer does not contain data
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_usr_buf_valid(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buf_last - Test if User Packet Buffer contains last data word
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the buffer last bit
//! @retval true - The buffer contains last data
//! @retval false - The buffer does not contain last data word
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_usr_buf_last (intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buf_empty - Test if User Packet Buffer is empty
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - result of reading the buffer empty bit
//! @retval true - The buffer is empty
//! @retval false - The buffer is not empty
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_usr_buf_empty(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buf_full - Test if User Packet Buffer is full
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return bool - Status of reading the hdmi rx user buffer full bit
//! @retval true - The buffer is full
//! @retval false - The buffer is not full
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_usr_buf_full(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buffer_flush - Flush User Packet Buffer
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_usr_buffer_flush(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buf_level - Read User Packet Buffer Level
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   level, number of data packets present in buffer
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_usr_buf_level(intel_hdmi21_rx_instance_t* instance, uint32_t* level);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_usr_buf_data - Read User Packet Buffer Data
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   data, packets data (updated with each read)
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_usr_buf_data(intel_hdmi21_rx_instance_t* instance, uint32_t* data);

//----------------------------------------------------------------------
//!
//! @briefintel_hdmi21_rx_config_aux_pckt_filter - Configure Auxiliary Interface packet filter
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[in]    bitmask, Bitmask consisting of USR_PKCT_FILTER_* options combined
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_config_aux_pckt_filter(intel_hdmi21_rx_instance_t* instance, uint32_t bitmask);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_ai_packet_data - Read Audio InfoFrame
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   ai_pckt_data, pointer to buffer for AM packet minimum size 23 byte
//! 				 Note buffer will overflow if undersized
//! 				 bytes 0 - 19  : Audio Metadata Packet
//!               bytes 20 - 22 : Audio Metadata Header
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_ai_packet_data(intel_hdmi21_rx_instance_t* instance, uint8_t* ai_pckt_data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_am_packet_data - Read Audio Metadata
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   am_pckt, pointer to buffer for AM packet minimum size 23 byte
//! 				 Note buffer will overflow if undersized
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_am_packet_data(intel_hdmi21_rx_instance_t* instance, uint8_t* am_pckt);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_vsi_packet_data - Get VSI Packet Data
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   vsi_pckt_data pointer to packet data array structure
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_vsi_packet_data(intel_hdmi21_rx_instance_t* instance, uint8_t* vsi_pckt_data);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_scdc_frl_locked - Get FRL locked bits
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return uint8_t - locked 4 bits indicating lock status for each lane in FRL mode
//!
//----------------------------------------------------------------------
uint8_t intel_hdmi21_rx_get_scdc_frl_locked (intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_scdc_frl_ffe_levels - Get FFE rate
//!        Note changing FFE level is an optional feature which may not be supported in the IP
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return uint8_t - ffe_levels
//!
//----------------------------------------------------------------------
uint8_t intel_hdmi21_rx_get_scdc_frl_ffe_levels (intel_hdmi21_rx_instance_t *instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_cvi_locked - Get Clocked Video Input Lock
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the rx instance
//!
//! @return bool - Status of reading the hdmi21 cvi locked bit
//! @retval true - The CVI is locked
//! @retval false - The CVI is not locked
//!
//----------------------------------------------------------------------
bool intel_hdmi21_rx_get_cvi_locked(intel_hdmi21_rx_instance_t *instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_get_cvi_config - Get the CVI config
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the rx instance_
//! @param[out] config - intel_hdmi21_rx_cvi_config_t* - pointer to the cvi instance
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_get_cvi_config(intel_hdmi21_rx_instance_t* instance,intel_hdmi21_rx_cvi_config_t* config);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_stop_cvi - Stop the CVI core
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_stop_cvi(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_start_cvi - Start the CVI core
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_start_cvi(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_restart_cvi - Restart the CVI core
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//!
//! @return void - none
//!
//----------------------------------------------------------------------
void intel_hdmi21_rx_restart_cvi(intel_hdmi21_rx_instance_t* instance);

//----------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_core_get_standard - Read current standard
//!
//! @param[in] instance - intel_hdmi21_rx_instance_t* - pointer to the intel_hdmi_rx_instance_t
//! @param[out]   standard, pointer to intel_hdmi_standard_t
//!
//! @return int - intel_hdmi_success if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments parameter invalid
//!
//----------------------------------------------------------------------
int intel_hdmi21_rx_core_get_standard(intel_hdmi21_rx_instance_t* instance,
                                      intel_hdmi_standard_t* standard);

#ifdef __cplusplus
}
#endif /* __cplusplus */
