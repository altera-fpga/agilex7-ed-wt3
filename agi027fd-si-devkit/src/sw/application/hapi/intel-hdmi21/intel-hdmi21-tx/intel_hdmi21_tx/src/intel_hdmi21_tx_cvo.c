/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "intel_hdmi21_tx_cvo_io.h"
#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_tx_cvo_regs.h"
#include "intel_hdmi21_tx_cvo.h"
#include <stdio.h>

int intel_hdmi21_tx_cvo_init(intel_hdmi21_tx_cvo_instance_t* instance, intel_hdmi21_tx_cvo_base_t base)
{
   	if(instance == NULL)
    		return intel_hdmi_invalid_instance;

    instance->base = base;

    return intel_hdmi_success;
}

int intel_hdmi21_tx_cvo_set_output_mode(intel_hdmi21_tx_cvo_instance_t* instance, 
                                        unsigned int bank_sel,
                                        const cvo_params_t* cvo_params,
                                        unsigned int vid_std,
                                        unsigned int sof_sample,
                                        unsigned int sof_line,
                                        unsigned int vco_clk_div)
{

   	if(instance == NULL)
    {
		return intel_hdmi_invalid_instance;
    }

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_BANK_SELECT[0x%x,%d]\n",INTEL_AXI2CV_BANK_SELECT,bank_sel);
    tx_write_reg(instance, INTEL_AXI2CV_BANK_SELECT, bank_sel);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VALID[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VALID,false);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VALID, false);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_CONTROL[0x%x,%d]\n",INTEL_AXI2CV_MODEX_CONTROL,cvo_params->sequential);
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_CONTROL[0x%x,%d]\n",INTEL_AXI2CV_MODEX_CONTROL,cvo_params->interlaced);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_CONTROL, ((cvo_params->sequential ? 1 : 0) << CVO_SEQUENTIAL_OUTPUT) | ((cvo_params->interlaced ? 1 : 0) << CVO_INTERLACED_OUTPUT));

    // Dimensions
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_SAMPLE_COUNT[0x%x,%d]\n",INTEL_AXI2CV_MODEX_SAMPLE_COUNT,cvo_params->sample_count);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_SAMPLE_COUNT, cvo_params->sample_count);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F0_LINE_COUNT[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F0_LINE_COUNT,cvo_params->f0_line_count);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F0_LINE_COUNT, cvo_params->f0_line_count);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F1_LINE_COUNT[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F1_LINE_COUNT,cvo_params->f1_line_count);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F1_LINE_COUNT, cvo_params->f1_line_count);

    // Blanking
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_HORIZONTAL_FRONT_PORCH[0x%x,%d]\n",INTEL_AXI2CV_MODEX_HORIZONTAL_FRONT_PORCH,cvo_params->h_front_porch);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_HORIZONTAL_FRONT_PORCH, cvo_params->h_front_porch);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_HORIZONTAL_SYNC_LENGTH[0x%x,%d]\n",INTEL_AXI2CV_MODEX_HORIZONTAL_SYNC_LENGTH,cvo_params->h_sync_length);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_HORIZONTAL_SYNC_LENGTH, cvo_params->h_sync_length);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_HORIZONTAL_BLANKING[0x%x,%d]\n",INTEL_AXI2CV_MODEX_HORIZONTAL_BLANKING,cvo_params->h_blanking);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_HORIZONTAL_BLANKING, cvo_params->h_blanking);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VERTICAL_FRONT_PORCH[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VERTICAL_FRONT_PORCH,cvo_params->v_front_porch);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VERTICAL_FRONT_PORCH, cvo_params->v_front_porch);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VERTICAL_SYNC_LENGTH[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VERTICAL_SYNC_LENGTH,cvo_params->v_sync_length);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VERTICAL_SYNC_LENGTH, cvo_params->v_sync_length);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VERTICAL_BLANKING[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VERTICAL_BLANKING,cvo_params->v_blanking);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VERTICAL_BLANKING, cvo_params->v_blanking);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F0_VERTICAL_FRONT_PORCH[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F0_VERTICAL_FRONT_PORCH,cvo_params->f0_v_front_porch);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F0_VERTICAL_FRONT_PORCH, cvo_params->f0_v_front_porch);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F0_VERTICAL_SYNC_LENGTH[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F0_VERTICAL_SYNC_LENGTH,cvo_params->f0_v_sync_length);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F0_VERTICAL_SYNC_LENGTH, cvo_params->f0_v_sync_length);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F0_VERTICAL_BLANKING[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F0_VERTICAL_BLANKING,cvo_params->f0_v_blanking);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F0_VERTICAL_BLANKING, cvo_params->f0_v_blanking);

    // Active data start
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_ACTIVE_PICTURE_LINE[0x%x,%d]\n",INTEL_AXI2CV_MODEX_ACTIVE_PICTURE_LINE,cvo_params->active_picture_line);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_ACTIVE_PICTURE_LINE, cvo_params->active_picture_line);
    // Field toggle parameterization
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F0_VERTICAL_RISING[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F0_VERTICAL_RISING,cvo_params->f0_v_rising);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F0_VERTICAL_RISING, cvo_params->f0_v_rising);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_FIELD_RISING[0x%x,%d]\n",INTEL_AXI2CV_MODEX_FIELD_RISING,cvo_params->field_rising);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_FIELD_RISING, cvo_params->field_rising);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_FIELD_FALLING[0x%x,%d]\n",INTEL_AXI2CV_MODEX_FIELD_FALLING,cvo_params->field_falling);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_FIELD_FALLING, cvo_params->field_falling);

    // Ancillary data insertion
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_ANCILLARY_LINE[0x%x,%d]\n",INTEL_AXI2CV_MODEX_ANCILLARY_LINE,cvo_params->ancillary_line);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_ANCILLARY_LINE, cvo_params->ancillary_line);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_F0_ANCILLARY_LINE[0x%x,%d]\n",INTEL_AXI2CV_MODEX_F0_ANCILLARY_LINE,cvo_params->f0_ancillary_line);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_F0_ANCILLARY_LINE, cvo_params->f0_ancillary_line);

    // h_sync/v_sync polarity
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_HSYNC_POLARITY[0x%x,%d]\n",INTEL_AXI2CV_MODEX_HSYNC_POLARITY,cvo_params->h_sync_polarity);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_HSYNC_POLARITY, cvo_params->h_sync_polarity);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VSYNC_POLARITY[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VSYNC_POLARITY,cvo_params->v_sync_polarity);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VSYNC_POLARITY, cvo_params->v_sync_polarity);

    // Genlock params
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_STANDARD[0x%x,%d]\n",INTEL_AXI2CV_MODEX_STANDARD,vid_std);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_STANDARD, vid_std);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_SOF_SAMPLE[0x%x,%d]\n",INTEL_AXI2CV_MODEX_SOF_SAMPLE,sof_sample);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_SOF_SAMPLE, sof_sample);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_SOF_LINE[0x%x,%d]\n",INTEL_AXI2CV_MODEX_SOF_LINE,sof_line);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_SOF_LINE, sof_line);

    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VCO_CLK_DIVIDER[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VCO_CLK_DIVIDER,vco_clk_div);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VCO_CLK_DIVIDER, vco_clk_div);

    // Revalidate the bank
    TXCVO_DEBUG_PRINTF("TXCVO: INTEL_AXI2CV_MODEX_VALID[0x%x,%d]\n",INTEL_AXI2CV_MODEX_VALID,true);
    cvo_write_reg(instance, INTEL_AXI2CV_MODEX_VALID, true);

    return intel_hdmi_success;
}

//=========================================================================================
//eof
