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
//! @brief HDMI 2.1 Rx interface
//!
//! @file intel_hdmi21_rx.c
//!
//--------------------------------------------------------------------------

#include <stdio.h>
#include <unistd.h>

#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_rx_io.h"
#include "intel_hdmi21_rx.h"
#include "intel_hdmi21_rx_edid.h"
#include "intel_hdmi21_rx_phy.h"
#include "intel_hdmi21_rx_regs.h"

// STATIC FUNCTIONS
void hdmi_rx_irq_mask_set(intel_hdmi21_rx_instance_t* instance, uint32_t enable_bits)
{
    rx_write_reg(instance ,INTEL_HDMI_RX_IRQ_MASK, (rx_read_reg(instance ,INTEL_HDMI_RX_IRQ_MASK) | enable_bits));
}

void hdmi_rx_irq_mask_clear(intel_hdmi21_rx_instance_t* instance, uint32_t clear_bits)
{
    rx_write_reg(instance ,INTEL_HDMI_RX_IRQ_MASK, (rx_read_reg(instance ,INTEL_HDMI_RX_IRQ_MASK) & ~clear_bits));
}

static void wr_hdmi_rx_scdc_frl_flt_ready (intel_hdmi21_rx_instance_t* instance, int32_t scdc_frl_flt_ready)
{
  uint32_t reg = rx_read_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_CONTROL);
  reg &= ~(INTEL_HDMI_RX_SCDC_FRL_CONTROL_FLT_READY_MSK << INTEL_HDMI_RX_SCDC_FRL_CONTROL_FLT_READY_OFST);
  reg |= scdc_frl_flt_ready ? (INTEL_HDMI_RX_SCDC_FRL_CONTROL_FLT_READY_MSK << INTEL_HDMI_RX_SCDC_FRL_CONTROL_FLT_READY_OFST) : 0;
  rx_write_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_CONTROL, reg);
}

static void wr_hdmi_rx_edid_ram_access(intel_hdmi21_rx_instance_t* instance, bool enable)
{
  uint32_t reg_val = rx_read_reg(instance ,INTEL_HDMI_RX_EDID_RAM_ACCESS_CONTROL) & ~INTEL_HDMI_RX_EDID_RAM_ACCESS_ENABLE;
  rx_write_reg(instance ,INTEL_HDMI_RX_EDID_RAM_ACCESS_CONTROL, reg_val | (enable ? INTEL_HDMI_RX_EDID_RAM_ACCESS_ENABLE : 0));
}
// Disable function as unused at present
// static void wr_hdmi_rx_scdc_frl_src_test_cfg (intel_hdmi21_rx_instance_t* instance, int32_t scdc_frl_src_test_cfg)
// {
//   uint32_t reg = rx_read_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_CONTROL);
//   uint32_t scdc_frl_src_test_cfg_int = (scdc_frl_src_test_cfg & INTEL_HDMI_RX_SCDC_FRL_CONTROL_SRC_TST_CFG_MSK) << INTEL_HDMI_RX_SCDC_FRL_CONTROL_SRC_TST_CFG_OFST;
//   reg |= scdc_frl_src_test_cfg_int;
//   rx_write_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_CONTROL, reg);
// }

int intel_hdmi21_rx_set_edid_ram_data (intel_hdmi21_rx_instance_t* instance, const uint8_t* edid_data,uint32_t edid_data_size)
{

    uint32_t edid_data_word;

    if(instance == NULL)
        return intel_hdmi_invalid_instance;
    if(edid_data_size > 256 || edid_data_size < 128 || (edid_data_size % 128) != 0)
        return intel_hdmi_invalid_arguments;

    printf("Loading RX Edid - ");

    intel_hdmi21_rx_hotplug(instance, 0);

    wr_hdmi_rx_scdc_frl_flt_ready (instance, 0);

    wr_hdmi_rx_edid_ram_access(instance, true);

    intel_hdmi21_rx_phy_reset(instance->phy,1);

    // Write to EDID RAM in 32 bit words
    for (int32_t i = 0; i < edid_data_size; i += 4) {
        edid_data_word =  ((uint32_t)edid_data[i]) |
                         (((uint32_t)edid_data[i + 1]) << 8) |  
                         (((uint32_t)edid_data[i + 2]) << 16) |  
                         (((uint32_t)edid_data[i + 3]) << 24);
        rx_write_reg(instance ,INTEL_HDMI_EDID_RAM_OFFSET + (i/4), edid_data_word);
    }

    usleep(1000000); //wait for 1s to toggle RX HPD to initiate updated EDID information read
    wr_hdmi_rx_edid_ram_access(instance, false);
    
    intel_hdmi21_rx_phy_reset(instance->phy,0);
    usleep(1000000);

    wr_hdmi_rx_scdc_frl_flt_ready (instance, 1);

    printf("Done\n");

    intel_hdmi21_rx_hotplug(instance, 1);
    

    return intel_hdmi_success;
}

int intel_hdmi21_rx_get_edid_ram_data (intel_hdmi21_rx_instance_t* instance, uint8_t* edid_data,uint32_t edid_data_size)
{
    uint32_t edid_data_word;

    if(instance == NULL)
      return intel_hdmi_invalid_instance;
    if(edid_data_size > 256 || edid_data_size < 128 || (edid_data_size % 128) != 0)
      return intel_hdmi_invalid_arguments;

    wr_hdmi_rx_edid_ram_access(instance, true);

    // Read from EDID RAM in 32 bit words
    for (int32_t i = 0; i < edid_data_size; i += 4) {
        edid_data_word = rx_read_reg(instance ,INTEL_HDMI_EDID_RAM_OFFSET + (i/4));
        edid_data[i]   = (uint8_t)((edid_data_word >> 0)  & 0xFF);
        edid_data[i+1] = (uint8_t)((edid_data_word >> 8)  & 0xFF);
        edid_data[i+2] = (uint8_t)((edid_data_word >> 16) & 0xFF);
        edid_data[i+3] = (uint8_t)((edid_data_word >> 24) & 0xFF);
    }
    wr_hdmi_rx_edid_ram_access(instance, false);

    return intel_hdmi_success;
}

int intel_hdmi21_rx_init(intel_hdmi21_rx_instance_t *instance, intel_hdmi21_rx_base_t base, intel_hdmi21_rx_phy_instance_t* phy_instance)
{
    if(instance == NULL)
      return intel_hdmi_invalid_instance;
    if(phy_instance == NULL)
      return intel_hdmi_invalid_arguments;

    instance->base = base;
    instance->phy = phy_instance;

    intel_hdmi21_rx_cvi_init(&(instance->cvi),base);

    /* Make sure FLT Ready bit is set */
    wr_hdmi_rx_scdc_frl_flt_ready(instance, 1);

    return intel_hdmi_success;
}

int intel_hdmi21_rx_hotplug(intel_hdmi21_rx_instance_t *instance, uint32_t hpd)
{
  if(instance == NULL)
      return intel_hdmi_invalid_instance;

  hpd &= (INTEL_HDMI_RX_HOTPLUG_DETECT_BIT |
          INTEL_HDMI_RX_HOTPLUG_INVERT_BIT |
          INTEL_HDMI_RX_CABLE_DET_INVERT_BIT);

  rx_write_reg(instance ,INTEL_HDMI_RX_HOTPLUG, hpd); 
  return intel_hdmi_success;
}

int intel_hdmi21_rx_get_status(intel_hdmi21_rx_instance_t* instance, intel_hdmi21_rx_status_t* rx_status)
{
  if (instance == NULL)
    return intel_hdmi_invalid_instance;
  if (rx_status == NULL)
    return intel_hdmi_invalid_arguments;

  uint32_t reg_status = rx_read_reg(instance ,INTEL_HDMI_RX_STATUS);

  rx_status->cable_detected = (reg_status >> INTEL_HDMI_RX_STATUS_CABLE_DETECT_OFST) & INTEL_HDMI_RX_STATUS_CABLE_DETECT_MSK;
  rx_status->rx_locked = (reg_status >> INTEL_HDMI_RX_STATUS_RX_LOCKED_OFST) & INTEL_HDMI_RX_STATUS_RX_LOCKED_MSK;
	rx_status->video_locked = (reg_status >> INTEL_HDMI_RX_STATUS_VID_LOCKED_OFST) & INTEL_HDMI_RX_STATUS_VID_LOCKED_MSK;

 if(((reg_status >> INTEL_HDMI_RX_STATUS_TMDS_RATIO_OFST) & INTEL_HDMI_RX_STATUS_TMDS_RATIO_MSK) == 0)
    rx_status->tmds_ratio = intel_hdmi_tmds_ratio_one_over_10;
  else
		rx_status->tmds_ratio = intel_hdmi_tmds_ratio_one_over_40;

  rx_status->scrambling_enabled = (reg_status >> INTEL_HDMI_RX_STATUS_SCRAMBLER_ENABLE_OFST) & INTEL_HDMI_RX_STATUS_SCRAMBLER_ENABLE_MSK;
  rx_status->av_muted = (reg_status >> INTEL_HDMI_RX_STATUS_AV_MUTED_OFST) & INTEL_HDMI_RX_STATUS_AV_MUTED_MSK;
  rx_status->lts_state = (reg_status >> INTEL_HDMI_RX_STATUS_LTS_STATE_OFST) & INTEL_HDMI_RX_STATUS_LTS_STATE_MSK;

  rx_status->frl_rate = (uint8_t)(rx_read_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_STATUS) >> INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_RATE_OFST) & 
                                    INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_RATE_MSK;

  return intel_hdmi_success;
}

int intel_hdmi21_rx_get_dvi_mode (intel_hdmi21_rx_instance_t *instance)
{
  if (instance == NULL)
		return 0;

  return (rx_read_reg(instance ,INTEL_HDMI_RX_LINK_MODE) & INTEL_HDMI_RX_LINK_MODE_DVI_BIT) ? 1 : 0;
}

uint8_t intel_hdmi21_rx_core_get_vic(intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
    return 0;

  return (uint8_t)(rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA1) & 0xff);
}

int intel_hdmi21_rx_get_color_information(intel_hdmi21_rx_instance_t* instance, intel_hdmi_color_depth_t* color_depth, intel_hdmi_color_space_t* color_space, uint8_t *full_range)
{
  if (instance == NULL)
    return intel_hdmi_invalid_instance;
  if (color_depth == NULL || color_space == NULL || full_range == NULL)
    return intel_hdmi_invalid_arguments;

  uint32_t color_reg = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_COLOR);
	uint32_t reg_avi_info_frame_DB_0 = rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA0);
	uint32_t reg_avi_info_frame_DB_1 = rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA1);

  uint32_t Y = (reg_avi_info_frame_DB_0 >> 13) & 0x3;
  uint32_t Q = (reg_avi_info_frame_DB_0 >> 26) & 0x3;
  uint32_t YQ = (reg_avi_info_frame_DB_1 >> 14) & 0x3;

  switch((color_reg >>INTEL_HDMI_RX_COLOR_DEPTH_OFST) & INTEL_HDMI_RX_COLOR_DEPTH_MSK)
  {
    case 0: // intentional fallthrough
    case 4: *color_depth = intel_hdmi_color_depth_bpc_8; break;
    case 5: *color_depth = intel_hdmi_color_depth_bpc_10; break;
    case 6: *color_depth = intel_hdmi_color_depth_bpc_12; break;
    case 7: *color_depth = intel_hdmi_color_depth_bpc_16; break;
    default: *color_depth = intel_hdmi_color_depth_bpc_unknown; break;
  }

  *color_space = (intel_hdmi_color_space_t)((color_reg >> INTEL_HDMI_RX_COLOR_ENCODING_OFST) & INTEL_HDMI_RX_COLOR_ENCODING_MSK);

	if(Y > 0)
		*full_range = (YQ == 1);
	else
	{
		if(Q == 0)
		{
      uint32_t vic = reg_avi_info_frame_DB_1 & 0x7f;
			*full_range = (vic != 1); // 640x480 is full range unless otherwise stated
		}
		else
			*full_range = (Q == 2);
	}

  return intel_hdmi_success;
}

int intel_hdmi21_rx_get_timings(intel_hdmi21_rx_instance_t* instance, intel_hdmi_timings_t* timings)
{
  if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if (timings == NULL)
		return intel_hdmi_invalid_arguments;

	uint32_t reg_video_color = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_COLOR);
	uint32_t reg_video_format = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_FORMAT);
	uint32_t reg_video_active = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_ACTIVE);
	uint32_t reg_video_front = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_FRONT);
	uint32_t reg_video_sync = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_SYNC);
	uint32_t reg_video_back = rx_read_reg(instance ,INTEL_HDMI_RX_VIDEO_BACK);

	// color Space
	intel_hdmi_color_space_t color_space = (intel_hdmi_color_space_t)((reg_video_color >> INTEL_HDMI_RX_COLOR_ENCODING_OFST) & INTEL_HDMI_RX_COLOR_ENCODING_MSK);

	timings->interlaced = (reg_video_format >> INTEL_HDMI_RX_VIDEO_FORMAT_OFST) & INTEL_HDMI_RX_VIDEO_FORMAT_MSK;

	timings->h_active = (reg_video_active >> INTEL_HDMI_RX_VIDEO_ACTIVE_HOR_OFST) & INTEL_HDMI_RX_VIDEO_ACTIVE_HOR_MSK;
	timings->v_active = (reg_video_active >> INTEL_HDMI_RX_VIDEO_ACTIVE_VER_OFST) & INTEL_HDMI_RX_VIDEO_ACTIVE_VER_MSK;

	timings->h_front = (reg_video_front >> INTEL_HDMI_RX_VIDEO_HOR_FRONT_OFST) & INTEL_HDMI_RX_VIDEO_HOR_FRONT_MSK;
	timings->v_front_a = (reg_video_front >> INTEL_HDMI_RX_VIDEO_VER_FRONT_A_OFST) & INTEL_HDMI_RX_VIDEO_VER_FRONT_A_MSK;
	timings->v_front_b = (reg_video_front >> INTEL_HDMI_RX_VIDEO_VER_FRONT_B_OFST) & INTEL_HDMI_RX_VIDEO_VER_FRONT_B_MSK;

	timings->h_sync = (reg_video_sync >> INTEL_HDMI_RX_VIDEO_H_SYNC_OFST) & INTEL_HDMI_RX_VIDEO_H_SYNC_MSK;
	timings->h_polarity = (reg_video_sync >> INTEL_HDMI_RX_VIDEO_H_SYNC_POL_OFST) & INTEL_HDMI_RX_VIDEO_H_SYNC_POL_MSK;
	timings->v_sync_a = (reg_video_sync >> INTEL_HDMI_RX_VIDEO_V_SYNC_A_OFST) & INTEL_HDMI_RX_VIDEO_V_SYNC_A_MSK;
	timings->v_sync_b = (reg_video_sync >> INTEL_HDMI_RX_VIDEO_V_SYNC_B_OFST) & INTEL_HDMI_RX_VIDEO_V_SYNC_B_MSK;
	timings->v_polarity = (reg_video_sync >> INTEL_HDMI_RX_VIDEO_V_SYNC_POL_OFST) & INTEL_HDMI_RX_VIDEO_V_SYNC_POL_MSK;

	timings->h_back = (reg_video_back >> INTEL_HDMI_RX_VIDEO_HOR_BACK_OFST) & INTEL_HDMI_RX_VIDEO_HOR_BACK_MSK;
	timings->v_back_a = (reg_video_back >> INTEL_HDMI_RX_VIDEO_VER_BACK_A_OFST) & INTEL_HDMI_RX_VIDEO_VER_BACK_A_MSK;
	timings->v_back_b = (reg_video_back >> INTEL_HDMI_RX_VIDEO_VER_BACK_B_OFST) & INTEL_HDMI_RX_VIDEO_VER_BACK_B_MSK;

	if(color_space == intel_hdmi_color_space_yuv420)
	{
		timings->h_active *= 2;
		timings->h_front *= 2;
		timings->h_sync *= 2;
		timings->h_back *= 2;
	}

	return intel_hdmi_success;
}

int intel_hdmi21_rx_avi_pckt_data (intel_hdmi21_rx_instance_t* instance, uint32_t* avi_pckt_data)
{
    if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if (avi_pckt_data == NULL)
		return intel_hdmi_invalid_arguments;

  int32_t avi_data0_3 = rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA0);
  int32_t avi_data4_7 = rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA1);
  int32_t avi_data8_11 = rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA2);
  int32_t avi_data12_14 = rx_read_reg(instance ,INTEL_HDMI_RX_AVI_PCKT_DATA3);
  
  avi_pckt_data[0] = (avi_data0_3 >> INTEL_HDMI_RX_AVI_PKT_PB0_OFST) & 0xFF;
  avi_pckt_data[1] = (avi_data0_3 >> INTEL_HDMI_RX_AVI_PKT_PB1_OFST) & 0xFF;
  avi_pckt_data[2] = (avi_data0_3 >> INTEL_HDMI_RX_AVI_PKT_PB2_OFST) & 0xFF;
  avi_pckt_data[3] = (avi_data0_3 >> INTEL_HDMI_RX_AVI_PKT_PB3_OFST) & 0xFF;
  
  avi_pckt_data[4] = (avi_data4_7 >> INTEL_HDMI_RX_AVI_PKT_PB4_OFST) & 0xFF;
  avi_pckt_data[5] = (avi_data4_7 >> INTEL_HDMI_RX_AVI_PKT_PB5_OFST) & 0xFF;
  avi_pckt_data[6] = (avi_data4_7 >> INTEL_HDMI_RX_AVI_PKT_PB6_OFST) & 0xFF;
  avi_pckt_data[7] = (avi_data4_7 >> INTEL_HDMI_RX_AVI_PKT_PB7_OFST) & 0xFF;
  
  avi_pckt_data[8] = (avi_data8_11 >> INTEL_HDMI_RX_AVI_PKT_PB8_OFST) & 0xFF;
  avi_pckt_data[9] = (avi_data8_11 >> INTEL_HDMI_RX_AVI_PKT_PB9_OFST) & 0xFF;
  avi_pckt_data[10] = (avi_data8_11 >> INTEL_HDMI_RX_AVI_PKT_PB10_OFST) & 0xFF;
  avi_pckt_data[11] = (avi_data8_11 >> INTEL_HDMI_RX_AVI_PKT_PB11_OFST) & 0xFF;
  
  avi_pckt_data[12] = (avi_data12_14 >> INTEL_HDMI_RX_AVI_PKT_PB12_OFST)& 0xFF;
  avi_pckt_data[13] = (avi_data12_14 >> INTEL_HDMI_RX_AVI_PKT_PB13_OFST) & 0xFF;
  avi_pckt_data[14] = (avi_data12_14 >> INTEL_HDMI_RX_AVI_PKT_PB14_OFST) & 0xFF;
  
	return intel_hdmi_success;
}

int intel_hdmi21_rx_config_usr_pckt_filter(intel_hdmi21_rx_instance_t* instance, uint32_t bitmask)
{
    if (instance == NULL)
		return intel_hdmi_invalid_instance;

  rx_write_reg(instance ,INTEL_HDMI_RX_USR_PCKT_FILTER, bitmask); 
  return intel_hdmi_success;
}


bool intel_hdmi21_rx_usr_buf_valid (intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
    return false;
  return (bool)(rx_read_reg(instance ,INTEL_HDMI_RX_USR_BUF_STATUS) & INTEL_HDMI_RX_USR_BUF_VALID_BIT);
}

bool intel_hdmi21_rx_usr_buf_last (intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
    return false;
  return (bool)(rx_read_reg(instance ,INTEL_HDMI_RX_USR_BUF_STATUS) & INTEL_HDMI_RX_USR_BUF_LAST_BIT);
}

bool intel_hdmi21_rx_usr_buf_empty (intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
    return false;
  return (bool)(rx_read_reg(instance ,INTEL_HDMI_RX_USR_BUF_STATUS) & INTEL_HDMI_RX_USR_BUF_EMPTY_BIT);
}

bool intel_hdmi21_rx_usr_buf_full (intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
    return false;
  return (bool)(rx_read_reg(instance ,INTEL_HDMI_RX_USR_BUF_STATUS) & INTEL_HDMI_RX_USR_BUF_FULL_BIT);
}

int intel_hdmi21_rx_usr_buffer_flush(intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
    return intel_hdmi_invalid_instance;
  rx_write_reg(instance ,INTEL_HDMI_RX_USR_BUF_STATUS, INTEL_HDMI_RX_USR_BUF_FLUSH_BIT); 
  return intel_hdmi_success;
}

int intel_hdmi21_rx_usr_buf_level(intel_hdmi21_rx_instance_t* instance, uint32_t* level)
{
  if (instance == NULL)
    return intel_hdmi_invalid_instance;
  if (level == NULL)
    return intel_hdmi_invalid_arguments;
  *level = rx_read_reg(instance ,INTEL_HDMI_RX_USR_BUF_LEVEL);
  return intel_hdmi_success;
}

int intel_hdmi21_rx_usr_buf_data(intel_hdmi21_rx_instance_t* instance, uint32_t* data)
{
  if (instance == NULL)
    return intel_hdmi_invalid_instance;
  if (data == NULL)
    return intel_hdmi_invalid_arguments;
  *data = rx_read_reg(instance ,INTEL_HDMI_RX_USR_BUF_DATA);
  return intel_hdmi_success;
}

int intel_hdmi21_rx_config_aux_pckt_filter(intel_hdmi21_rx_instance_t* instance, uint32_t bitmask)
{
  if (instance == NULL)
    return intel_hdmi_invalid_instance;
            
  rx_write_reg(instance ,INTEL_HDMI_RX_AUX_PCKT_FILTER, bitmask); 
  return intel_hdmi_success;
}

int intel_hdmi21_rx_get_ai_packet_data(intel_hdmi21_rx_instance_t* instance, uint8_t* ai_pckt_data)
{
  if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if (ai_pckt_data == NULL)
		return intel_hdmi_invalid_arguments;

  uint32_t ai_data0_3 = rx_read_reg(instance ,INTEL_HDMI_RX_AI_PCKT_DATA0);
  uint32_t ai_data4_5 = rx_read_reg(instance ,INTEL_HDMI_RX_AI_PCKT_DATA1);

  ai_pckt_data[0] = ai_data0_3 & 0xFF;
  ai_pckt_data[1] = (ai_data0_3 >>8) & 0xFF;
  ai_pckt_data[2] = (ai_data0_3 >>16) & 0xFF;
  ai_pckt_data[3] = (ai_data0_3 >>24) & 0xFF;
  
  ai_pckt_data[4] = ai_data4_5 & 0xFF;
  ai_pckt_data[5] = (ai_data4_5 >>8) & 0xFF;

  return intel_hdmi_success; 
}

int intel_hdmi21_rx_get_am_packet_data(intel_hdmi21_rx_instance_t* instance, uint8_t* am_pckt)
{
  if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if (am_pckt == NULL)
		return intel_hdmi_invalid_arguments;

  int32_t am_hb0_2 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA0);
  int32_t am_data0_3 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA1);
  int32_t am_data4_6 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA2);
  int32_t am_data7_10 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA3);
  int32_t am_data11_13 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA4);
  int32_t am_data14_17 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA5);
  int32_t am_data18_19 = rx_read_reg(instance ,INTEL_HDMI_RX_AM_PCKT_DATA6);
 
  am_pckt[0] = (am_data0_3 >> INTEL_HDMI_RX_AM_PKT_DATA_PB0_OFST) & 0xFF;
  am_pckt[1] = (am_data0_3 >> INTEL_HDMI_RX_AM_PKT_DATA_PB1_OFST) & 0xFF;
  am_pckt[2] = (am_data0_3 >> INTEL_HDMI_RX_AM_PKT_DATA_PB2_OFST) & 0xFF;
  am_pckt[3] = (am_data0_3 >> INTEL_HDMI_RX_AM_PKT_DATA_PB3_OFST) & 0xFF;
  
  am_pckt[4] = (am_data4_6 >> INTEL_HDMI_RX_AM_PKT_DATA_PB4_OFST) & 0xFF;
  am_pckt[5] = (am_data4_6 >> INTEL_HDMI_RX_AM_PKT_DATA_PB5_OFST) & 0xFF;
  am_pckt[6] = (am_data4_6 >> INTEL_HDMI_RX_AM_PKT_DATA_PB6_OFST) & 0xFF;
  
  am_pckt[7] = (am_data7_10 >> INTEL_HDMI_RX_AM_PKT_DATA_PB7_OFST) & 0xFF;
  am_pckt[8] = (am_data7_10 >> INTEL_HDMI_RX_AM_PKT_DATA_PB8_OFST) & 0xFF;
  am_pckt[9] = (am_data7_10 >> INTEL_HDMI_RX_AM_PKT_DATA_PB9_OFST) & 0xFF;
  am_pckt[10] = (am_data7_10 >> INTEL_HDMI_RX_AM_PKT_DATA_PB10_OFST) & 0xFF;
  
  am_pckt[11] = (am_data11_13 >> INTEL_HDMI_RX_AM_PKT_DATA_PB11_OFST) & 0xFF;
  am_pckt[12] = (am_data11_13 >> INTEL_HDMI_RX_AM_PKT_DATA_PB12_OFST) & 0xFF;
  am_pckt[13] = (am_data11_13 >> INTEL_HDMI_RX_AM_PKT_DATA_PB13_OFST) & 0xFF;
  
  am_pckt[14] = (am_data14_17 >> INTEL_HDMI_RX_AM_PKT_DATA_PB14_OFST) & 0xFF;
  am_pckt[15] = (am_data14_17 >> INTEL_HDMI_RX_AM_PKT_DATA_PB15_OFST) & 0xFF;
  am_pckt[16] = (am_data14_17 >> INTEL_HDMI_RX_AM_PKT_DATA_PB16_OFST) & 0xFF;
  am_pckt[17] = (am_data14_17 >> INTEL_HDMI_RX_AM_PKT_DATA_PB17_OFST) & 0xFF;
  
  am_pckt[18] = (am_data18_19 >> INTEL_HDMI_RX_AM_PKT_DATA_PB18_OFST) & 0xFF;
  am_pckt[19] = (am_data18_19 >> INTEL_HDMI_RX_AM_PKT_DATA_PB19_OFST) & 0xFF;
  
  am_pckt[20] = (am_hb0_2 >> INTEL_HDMI_RX_AM_PKT_DATA_HB0_OFST) & 0xFF;
  am_pckt[21] = (am_hb0_2 >> INTEL_HDMI_RX_AM_PKT_DATA_HB1_OFST) & 0xFF;
  am_pckt[22] = (am_hb0_2 >> INTEL_HDMI_RX_AM_PKT_DATA_HB2_OFST) & 0xFF;

  return intel_hdmi_success; 
}

int intel_hdmi21_rx_get_vsi_packet_data(intel_hdmi21_rx_instance_t* instance, uint8_t* vsi_pckt_data)
{
  if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if (vsi_pckt_data == NULL)
		return intel_hdmi_invalid_arguments;

  uint32_t vsi_data0_3 = rx_read_reg(instance ,INTEL_HDMI_RX_VSI_PCKT_DATA0);
  uint32_t vsi_data4_7 = rx_read_reg(instance ,INTEL_HDMI_RX_VSI_PCKT_DATA1);
  
  vsi_pckt_data[0] = (vsi_data0_3 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB0_OFST) & 0xFF;
  vsi_pckt_data[1] = (vsi_data0_3 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB1_OFST) & 0xFF;
  vsi_pckt_data[2] = (vsi_data0_3 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB2_OFST) & 0xFF;
  vsi_pckt_data[3] = (vsi_data0_3 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB3_OFST) & 0xFF;
  
  vsi_pckt_data[4] = (vsi_data4_7 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB4_OFST) & 0xFF;
  vsi_pckt_data[5] = (vsi_data4_7 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB5_OFST) & 0xFF;
  vsi_pckt_data[6] = (vsi_data4_7 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB6_OFST) & 0xFF;
  vsi_pckt_data[7] = (vsi_data4_7 >> INTEL_HDMI_RX_VSI_PKT_DATA_PB7_OFST) & 0xFF;
  
  return intel_hdmi_success; 
}

uint8_t intel_hdmi21_rx_get_scdc_frl_locked (intel_hdmi21_rx_instance_t* instance)
{
  if (instance == NULL)
		return (uint8_t)0;

  return (uint8_t)(rx_read_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_STATUS) >> INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_LOCKED_OFST) & 
                                    INTEL_HDMI_RX_SCDC_FRL_STATUS_FLT_LOCKED_MSK;
}

uint8_t intel_hdmi21_rx_get_scdc_frl_rate (intel_hdmi21_rx_instance_t *instance)
{
  if (instance == NULL)
		return (uint8_t)0;

  return (uint8_t)(rx_read_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_STATUS) >> INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_RATE_OFST) & 
                                    INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_RATE_MSK;
}

uint8_t intel_hdmi21_rx_get_scdc_frl_ffe_levels (intel_hdmi21_rx_instance_t *instance)
{
  if (instance == NULL)
		return intel_hdmi_invalid_instance;

  return (uint8_t)(rx_read_reg(instance ,INTEL_HDMI_RX_SCDC_FRL_STATUS) >> INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_FFE_LVL_OFST) & 
                                    INTEL_HDMI_RX_SCDC_FRL_STATUS_FRL_FFE_LVL_MSK;
}

bool intel_hdmi21_rx_get_cvi_locked(intel_hdmi21_rx_instance_t *instance)
{
  if (instance == NULL)
		return false;

  return intel_hdmi21_rx_cvi_is_stream_stable(&(instance->cvi));
}

int intel_hdmi21_rx_get_cvi_config(intel_hdmi21_rx_instance_t* instance,intel_hdmi21_rx_cvi_config_t* config)
{
  if(instance == NULL)
    return intel_hdmi_invalid_instance;

  config->x = intel_hdmi21_rx_cvi_get_active_sample_count(&(instance->cvi));  //-- Width
  config->y = intel_hdmi21_rx_cvi_get_active_line_count_f0(&(instance->cvi)); //-- Using f0 height only

  config->interlace = intel_hdmi21_rx_cvi_is_interlaced(&(instance->cvi));
  config->color_space = intel_hdmi21_rx_cvi_get_color_space(&(instance->cvi));

  if (config->interlace)
  {
    config->y += intel_hdmi21_rx_cvi_get_active_line_count_f1(&(instance->cvi)); // height is f0 + f1
  }

  // note encoding is *not* the same as in HDMI reg 6
  config->color_depth = intel_hdmi21_rx_cvi_get_bit_width(&(instance->cvi));
  return intel_hdmi_success;
}

void intel_hdmi21_rx_stop_cvi(intel_hdmi21_rx_instance_t* instance)
{
  if(instance != NULL)
  {
    intel_hdmi21_rx_cvi_stop(&(instance->cvi));
  }
}

void intel_hdmi21_rx_start_cvi(intel_hdmi21_rx_instance_t* instance)
{
  if(instance != NULL)
  {
    intel_hdmi21_rx_cvi_start(&(instance->cvi));
  }
}

void intel_hdmi21_rx_restart_cvi(intel_hdmi21_rx_instance_t* instance)
{
    if (intel_hdmi21_rx_cvi_is_overflowed(&(instance->cvi)))
    {
        intel_hdmi21_rx_cvi_clear_overflow_flag(&(instance->cvi));
    }
    intel_hdmi21_rx_cvi_start(&(instance->cvi));
}

int intel_hdmi21_rx_core_get_standard(intel_hdmi21_rx_instance_t* instance, intel_hdmi_standard_t* standard)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if (standard == NULL)
		return intel_hdmi_invalid_arguments;

	standard->is_valid = 0;
	bool valid;
	uint32_t pixel_clock;

  int ret_code = intel_hdmi21_rx_phy_get_tmds_freq(instance->phy, &pixel_clock, &valid);
  if((ret_code == intel_hdmi_success) && valid)
  {
    ret_code = intel_hdmi21_rx_get_color_information(instance, &(standard->color_depth), &(standard->color_space), &(standard->full_range));

    if(ret_code == intel_hdmi_success)
    {
      float color_depth_ratio = 1.0f;
      switch(standard->color_depth)
      {
        case intel_hdmi_color_depth_bpc_10:
          color_depth_ratio = 10.0f / 8;
          break;
        case intel_hdmi_color_depth_bpc_12:
          color_depth_ratio = 12.0f / 8;
          break;
        case intel_hdmi_color_depth_bpc_16:
          color_depth_ratio = 16.0f / 8;
          break;
        default:
          color_depth_ratio = 8.0f / 8;
          break;
      }

      // Timings
      standard->active_x = intel_hdmi21_rx_cvi_get_active_sample_count(&(instance->cvi));
      standard->active_y = intel_hdmi21_rx_cvi_get_active_line_count_f0(&(instance->cvi));
      standard->progressive = intel_hdmi21_rx_cvi_is_interlaced(&(instance->cvi)) ? false : true;

      if((standard->active_x != 0) && (standard->active_y != 0) && (standard->color_depth != intel_hdmi_color_depth_bpc_unknown))
      {
        standard->full_x = intel_hdmi21_rx_cvi_get_total_sample_count(&(instance->cvi));
        standard->full_y = intel_hdmi21_rx_cvi_get_total_line_count_f0(&(instance->cvi));

        if(!standard->progressive)
        {
          standard->active_y += intel_hdmi21_rx_cvi_get_active_line_count_f1(&(instance->cvi));
          standard->full_y += intel_hdmi21_rx_cvi_get_total_line_count_f1(&(instance->cvi));
        }

        standard->centi_rate = (uint32_t)(((uint64_t)pixel_clock * 10000) / (standard->full_x * standard->full_y * color_depth_ratio));
        // Check if parameters are valid
        standard->is_valid = ((standard->centi_rate < (240 * 100)) && (standard->centi_rate > 0));
      }
    }
  }

	return ret_code;
}
