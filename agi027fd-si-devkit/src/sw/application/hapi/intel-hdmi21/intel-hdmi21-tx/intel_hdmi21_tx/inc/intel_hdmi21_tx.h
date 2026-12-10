/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#ifndef __INTEL_HDMI_TX_H__
#define __INTEL_HDMI_TX_H__

#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
//#include "sys/alt_alarm.h"

#include "intel_hdmi21_tx_io.h"
#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_common_scdc_regs.h"
#include "intel_hdmi21_common_i2c.h"
#include "intel_hdmi21_common_video_types.h"
#include "intel_hdmi21_tx_cvo.h"
#include "intel_hdmi21_tx_phy.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#define LINK_TRAINING_PASSED 0
#define LINK_TRAINING_IN_PROGRESS 1
#define LINK_TRAINING_TIMEOUT 2

#define ALARM_TICK_200ms 2000000    // Value in uS
#define ALARM_TICK_2ms 2000         //Value in uS

#define HDMI_TX_MAX_FRL_RATE 5

// Offsets from start of HDMI IP address space in 32bit words
#define INTEL_HDMI_TX_I2C_MASTER_OFFSET (0x0000)
#define INTEL_HDMI_CVO_OFFSET           (0x0010)
#define INTEL_HDMI_TX_HDCP_OFFSET       (0x0210)
#define INTEL_HDMI_TX_REG_OFFSET        (0x0310)



#define HDMI21TX_ENABLE_DEBUG_PRINT true

#define HDMI21TX_DEBUG_PRINTF if (HDMI21TX_ENABLE_DEBUG_PRINT) printf

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi21_tx_link_training_state_t - The typedef for the link training state in HDMI 2.1 TxClass
//!
//--------------------------------------------------------------------------
typedef enum
{
	link_training_init, // initial source state - waiting for hotplug event
	link_training_LTS1,
	link_training_LTS2,
	link_training_LTS3,
	link_training_LTS4,
	link_training_LTSL,
	link_training_LTSP,
	link_training_invalid,
} intel_hdmi21_tx_link_training_state_t;

//--------------------------------------------------------------------------
//!
//! @brief intel_hdmi21_rx_instance - The typedef for the storing instance info for the HDMI 2.1 TxClass
//!
//--------------------------------------------------------------------------
typedef struct intel_hdmi21_tx_instance
{
	intel_hdmi21_tx_base_t base;

	// subcomponents
	intel_hdmi21_tx_phy_instance_t *phy;
	intel_hdmi_common_i2c_instance_t i2c_instance;
	intel_hdmi21_tx_cvo_instance_t cvo;

	// Link Training
	bool status_link_training_timeout;
	bool enable_link_training_timeout;
	struct timespec value_link_training_timeout;

	bool status_2ms_timeout;
	bool enable_2ms_timeout;
	struct timespec value_2ms_timeout;

	int32_t source_test_config;

	bool sink_supports_frl;
	uint8_t scdc_sink_version;
	int32_t max_frl_rate;
	int32_t frl_rate;
	int32_t frl_start;
	intel_hdmi21_tx_link_training_state_t link_training_state;
	bool wait_phy_ready;
} intel_hdmi21_tx_instance_t;

//----------------------------------------------------------------------
//! @brief 		intel_hdmi21_tx_init - Initialise HDMI 2.1 TX instance
//!
//! @param[in] instance - intel_hdmi21_tx_instance_t* - pointer to the intel_hdmi_tx_instance_t
//! @param[in] base - intel_hdmi21_tx_base_t - base address of HDMI TX IP
//! @param[in] phy_instance - intel_hdmi21_tx_phy_instance_t*
//!
//! @return    intel_hdmi_success if successful
//!			   intel_hdmi_invalid_instance invalid instance parameter
//!
//----------------------------------------------------------------------
int intel_hdmi21_tx_init (intel_hdmi21_tx_instance_t* instance, intel_hdmi21_tx_base_t tx_base, intel_hdmi21_tx_phy_instance_t* phy_instance);

//----------------------------------------------------------------------
//! @brief 		Enable HDMI output
//!
//! @param[in] instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in] enable select(1 enables output 0 stops output)//
//!
//! @return    intel_hdmi_success if successful
//!			   intel_hdmi_invalid_instance invalid instance parameter
//!
//----------------------------------------------------------------------
int intel_hdmi21_tx_enable(intel_hdmi21_tx_instance_t *instance, uint32_t enable);

//----------------------------------------------------------------------
//! @brief 		Get Hotplug Detect pin state
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//!
//! @return       enabled 1 pin state is high, 0 pin state is low
//----------------------------------------------------------------------
uint8_t intel_hdmi21_tx_get_hotplug_detect(intel_hdmi21_tx_instance_t *instance);

//----------------------------------------------------------------------
//! @brief TX Servicing
//! This function must be called regulary from the application to progress the link training state machine
//! and monitor FRL operation
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//!
//! @return       current state
//----------------------------------------------------------------------
intel_hdmi21_tx_link_training_state_t intel_hdmi21_tx_poll(intel_hdmi21_tx_instance_t *instance);

//----------------------------------------------------------------------
//! @brief This function is called to request the link training state machine
//! train at a new rate
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    rate,the new rate to 
//!
//! @return       void - none
//----------------------------------------------------------------------
void intel_hdmi21_tx_set_frl_rate(intel_hdmi21_tx_instance_t* instance, uint32_t rate);
uint32_t intel_hdmi21_tx_get_frl_rate(intel_hdmi21_tx_instance_t* instance);
uint32_t intel_hdmi21_tx_get_frl_start(intel_hdmi21_tx_instance_t* instance);

//----------------------------------------------------------------------
//! @brief Start TX reconfig with defined FRL rate
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    rate FRL Rate
//! 	0 : No FRL(TMDS) *
//!		1 : FRL @3 Gbps per lane on 3 lanes
//!		2 : FRL @6 Gbps per lane on 3 lanes
//!		3 : FRL @6 Gbps per lane on 4 lanes
//! 	4 : FRL @8 Gbps per lane on 4 lanes
//!		5 : FRL @10 Gbps per lane on 4 lanes
//! 	6 : FRL @12 Gbps per lane on 4 lanes
//!
//! @return       intel_hdmi_success           if successful
//!				  intel_hdmi_invalid_instance invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_reconfig(intel_hdmi21_tx_instance_t *instance, uint32_t rate);

//----------------------------------------------------------------------
//! @brief Stop HDMI Tx Video Transmission
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//!
//! @return       intel_hdmi_success           if successful
//!              intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_stop_transmit(intel_hdmi21_tx_instance_t* instance);

//----------------------------------------------------------------------
//! @brief Set interlaced mode
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    interlaced select (1 interlaced 0 not interlaced)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_set_interlaced_mode(intel_hdmi21_tx_instance_t* instance, uint32_t interlaced);

//----------------------------------------------------------------------
//! @brief Set TMDS config
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    enable_scrambling select (1 enable 0 not enable)
//! @param[in]    tmds_ratio one of { intel_hdmi_tmds_ratio_one_over_10, intel_hdmi_tmds_ratio_one_over_40 }
//!
//! @return       intel_hdmi_success           if successful
//!              intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_set_tmds_config(intel_hdmi21_tx_instance_t* instance, uint8_t enable_scrambling, intel_hdmi_tmds_ratio_t tmds_ratio);

//----------------------------------------------------------------------
//! @brief Send GCP packet with AV mute set
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    avmute_set select (1 bit set 0 bit clear)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_avmute_set(intel_hdmi21_tx_instance_t* instance, int32_t avmute_set);

//----------------------------------------------------------------------
//! @brief Send GCP packet with AV mute set
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    avmute_clear select (1 bit set 0 bit clear)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_avmute_clear(intel_hdmi21_tx_instance_t* instance, int32_t avmute_clear);

//----------------------------------------------------------------------
//! @brief Set DVI mode
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    enable select (1 sets DVI mode 0 clears DVI mode)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_set_dvi_mode(intel_hdmi21_tx_instance_t *instance, uint8_t enable);

//----------------------------------------------------------------------
//! @brief Set timing parameters
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    timings pointer to timing parameter structure
//! @param[in]    color_space required color space
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_set_timings(intel_hdmi21_tx_instance_t* instance, const intel_hdmi_timings_t* timings, intel_hdmi_color_space_t color_space);

//----------------------------------------------------------------------
//! @brief Set output depth
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    color_depth required color depth
//! 					One of intel_hdmi_color_depth_bpc_8   (24 bits per pixel)
//!						   intel_hdmi_color_depth_bpc_10  (30 bits per pixel)
//!						   intel_hdmi_color_depth_bpc_12  (36 bits per pixel)
//!						   intel_hdmi_color_depth_bpc_16  (48 bits per pixel)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_set_color_depth(intel_hdmi21_tx_instance_t* instance, intel_hdmi_color_depth_t color_depth);

//----------------------------------------------------------------------
//! @brief Set output color space (format)
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    color_space required color format
//! 					One of intel_hdmi_color_space_rgb444
//!						   intel_hdmi_color_space_yuv422
//!						   intel_hdmi_color_space_yuv444
//!						   intel_hdmi_color_space_yuv420
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_set_color_space(intel_hdmi21_tx_instance_t* instance, intel_hdmi_color_space_t color_space);

//----------------------------------------------------------------------
//! @brief Set output oversampling
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    oversample required oversample
//! 					One of 0 - no oversampling
//!						   1 - oversample x3
//!						   1 - oversample x4
//!						   1 - oversample x5
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_set_oversampling(intel_hdmi21_tx_instance_t* instance, uint32_t oversample);

//----------------------------------------------------------------------
//! @brief Enable AVI infoframe transmission
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    enable select (1 enables transmission or 0 stops transmission)
//!
//! @return       intel_hdmi_success           if successful
//!              intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_enable_avi_infoframe(intel_hdmi21_tx_instance_t* instance, int32_t enable);

//----------------------------------------------------------------------
//! @brief Set AVI infoframe Packet Data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    avi pointer to AVI data, one byte per word, 15 words total
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_avi_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* avi);

//----------------------------------------------------------------------
//! @brief Enable Vendor Specific infoframe transmission
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    enable select (1 enables transmission or 0 stops transmission)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_enable_vs_infoframe(intel_hdmi21_tx_instance_t* instance, int32_t enable);

//----------------------------------------------------------------------
//! @brief Set Vendor Specific infoframe Packet Data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    length frame length
//! @param[in]    packet_version frame version
//! @param[in]    packet_type frame type
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_vsi_packet_header(intel_hdmi21_tx_instance_t* instance, uint32_t length, uint32_t packet_version, uint32_t packet_type);

//----------------------------------------------------------------------
//! @brief Set Vendor Specific infoframe Packet Data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    vsi pointer to VSI data, one byte per word, 7 words total
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_vsi_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* vsi);

//----------------------------------------------------------------------
//! @brief Set User Packet Control
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    number_of_slots
//! @param[in]    packet_slot
//! @param[in]    packet_mode
//!               1 - Contents of the user packet carousel cleared after sending.
//!               0 - All defined user packets will be sent every frame
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_user_packet_ctrl(intel_hdmi21_tx_instance_t* instance, uint32_t number_of_slots, uint32_t packet_slot, uint32_t packet_mode);

//----------------------------------------------------------------------
//! @brief Set User Packet Data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    user_packet pointer to user packet data, one byte per word, 31 words total
//!               Words 0  - 27 - User Packet Data
//!              Words 28 - 30 - User Packet Header
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_user_packet_data(intel_hdmi21_tx_instance_t* instance, uint32_t* user_packet);

//----------------------------------------------------------------------
//! @brief Enable Audio infoframe transmission
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    enable select (1 enables transmission or 0 stops transmission)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_enable_audio_infoframe(intel_hdmi21_tx_instance_t* instance, int32_t enable);

//----------------------------------------------------------------------
//! @brief Set Audio Infoframe Data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    ai_data pointer to user packet data, 2 words total:
//!               Word 0:
//! 				 [7:0] Checksum
//! 				 [10:8] CC - Channel count
//! 				 [11] Reserved
//! 				 [15:12] CT - Audio Format type
//! 				 [17:16] SS - Bits-per-audio sample
//! 				 [20:18] SF - Sampling Frequency
//! 				 [23:21] Reserved
//! 				 [31:24] CXT
//!               Word 1:
//! 				 [7:0] CA - Speaker location allocation
//! 				 [9:8] LFEPBL - LFE playback level information, dB
//! 				 [10] Reserved
//! 				 [14:11] LSV - Level shift information, dB
//! 				 [15] DM_INH - Down-mix inhibit flag
//! 				 [31:16] Reserved
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!               intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_ai_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* ai_data);

//----------------------------------------------------------------------
//! @brief Enable Audio Metadata transmission
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    enable select (1 enables transmission or 0 stops transmission)
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_enable_audio_metadata(intel_hdmi21_tx_instance_t* instance, int32_t enable);

//----------------------------------------------------------------------
//! @brief Set Audio Metadata Packet Data
//!
//! @param[in]    instance, pointer to the intel_hdmi21_tx_instance_t
//! @param[in]    am_packet pointer to AM data, 23 words total
//!               Words 0  - 19 - AM Packet Data
//!               Words 20 - 22 - AM Packet Header
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//!              intel_hdmi_invalid_arguments invalid parameter
//----------------------------------------------------------------------
int	intel_hdmi21_tx_am_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* am_packet);

//----------------------------------------------------------------------
//! @brief         Set the CVO output mode
//!
//! @param[in]     instance pointer to the intel_hdmi21_rx_cvi_instance_t
//! @param[in]     bank_sel The tx bank
//! @param[in]     cvo_params the CVO configuration parameters
//! @param[in]     vid_std the video standard to be output
//! @param[in]     sof_sample the sof sample value
//! @param[in]     sof_line the sof line value
//! @param[in]     vco_clk_div the vco clock divider
//!
//! @return       intel_hdmi_success           if successful
//!               intel_hdmi_invalid_instance  invalid instance parameter
//----------------------------------------------------------------------
int intel_hdmi21_tx_set_output_mode(intel_hdmi21_tx_instance_t* hdmi_tx, unsigned int bank_sel, const cvo_params_t* cvo_params,
								unsigned int vid_std, unsigned int sof_sample, unsigned int sof_line, unsigned int vco_clk_div);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __INTEL_HDMI_TX_H__ */
