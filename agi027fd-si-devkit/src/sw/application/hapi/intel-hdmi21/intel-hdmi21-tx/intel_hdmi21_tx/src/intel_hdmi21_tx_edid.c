/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <stdio.h>
#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_common_i2c.h"
#include "intel_hdmi21_tx_edid.h"

//-- HDMI 2.0 Data Block definitions
#define EDID_VIDEO_DATA_BLOCK              2
#define EDID_VENDOR_SPECIFIC_DATA_BLOCK    3

#define INTEL_HDMI_EDID_BLOCK_SIZE           (0x80)

#define EDID_OFFSET_NUMBER_OF_EXT_BLOCKS    (0x7E)
#define CTA_EXT_Y444_SUPPORT_BIT            (1<<5)
#define CTA_EXT_Y422_SUPPORT_BIT            (1<<4)

#define CTA_HF_VSDB_SCDC_SUPPORT_BIT        (1<<7)


#define edid_read_sink_reg(x) intel_hdmi_common_i2c_read_extended(&(instance->i2c_instance), (0xA1 >> 1), (x))

void intel_hdmi21_tx_update_sink_version(intel_hdmi21_tx_instance_t* instance,intel_hdmi_sink_format_support_t* sink_format_support);

int intel_hdmi21_tx_edid_get_sink_status(intel_hdmi21_tx_instance_t* instance, uint8_t* edid_header_valid, uint32_t* edid_size)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if((edid_header_valid == NULL) || (edid_size == NULL))
		return intel_hdmi_invalid_arguments;

	uint32_t headerSize = 8;
	(*edid_header_valid) = 1;
	(*edid_size) = 0;
	for(uint32_t i = 0; i < headerSize; i++)
	{
		uint8_t val = edid_read_sink_reg(i);
		(*edid_header_valid) &= (((i == 0 || i == (headerSize - 1)) && val == 0) || (val == 0xFF)) ? 1 : 0;
	}

	if((*edid_header_valid))
	{
		const uint32_t numberOfExtensionsOffset = 126;
		uint32_t numberOfExtensions = edid_read_sink_reg(numberOfExtensionsOffset);
		(*edid_size) = (numberOfExtensions + 1) * INTEL_HDMI_EDID_BLOCK_SIZE;
	}

	return intel_hdmi_success;
}

int intel_hdmi21_tx_edid_get_sink_data(intel_hdmi21_tx_instance_t* instance, uint8_t* edid_data, uint32_t edid_data_size, uint8_t* valid, uint32_t* edid_size)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

	int ret_code = intel_hdmi21_tx_edid_get_sink_status(instance, valid, edid_size);
	if((ret_code == intel_hdmi_success) && (*valid != 0))
	{
		if (edid_data_size < (*edid_size))
			return intel_hdmi_invalid_arguments;
		uint8_t checksum = 0;
		for (uint32_t i = 0; i < (*edid_size); i++)
		{
			uint8_t val = edid_read_sink_reg(i);
			edid_data[i] = val;
			checksum += val;
			if((i % INTEL_HDMI_EDID_BLOCK_SIZE) == (INTEL_HDMI_EDID_BLOCK_SIZE - 1))
				(*valid) &= (checksum == 0);
		}
	}

	return ret_code;
}

int intel_hdmi21_tx_edid_get_sink_support(intel_hdmi21_tx_instance_t *instance, const uint8_t* edid_data, intel_hdmi_sink_format_support_t* format_support)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
	if(edid_data == NULL || format_support == NULL)
		return intel_hdmi_invalid_arguments;

    //-- Default to indicating no supported formats
    format_support->sinkName[0]    = '\0';
    format_support->y444_supported = false;
    format_support->y422_supported = false;
    format_support->scdc_present   = false;
    format_support->max_frl_rate   = 0;
    format_support->max_tmds_char_rate = 0;

    //-- EDID must be version 1.3
    if (   edid_data[0x12] != 0x01
        || edid_data[0x13] != 0x03 ) {
        return EDID_ERROR_VERSION_NOT_V1_3;
    }
    
    //-- Extract the name of the sink monitor from a Monitor Descriptor Block
    // Cycle through Descriptor blocks looking for Display Product Name (starts 00 00 00 FC 00)
    for (uint32_t startOfDescriptor = 0x36; startOfDescriptor < 0x7E; startOfDescriptor += 18)
    {
        if (   edid_data[startOfDescriptor+0] == 0x00
            && edid_data[startOfDescriptor+1] == 0x00
            && edid_data[startOfDescriptor+2] == 0x00
            && edid_data[startOfDescriptor+3] == 0xFC
            && edid_data[startOfDescriptor+4] == 0x00 )
        {
            uint32_t i = 0;
            // Copy name from byte 5 to end of descriptor
            while (i < sizeof(format_support->sinkName) && i < 13)
            {
                format_support->sinkName[i] = edid_data[startOfDescriptor + 5 + i];
                // OxA indicates end of display name in descriptor - replace with '\0'
                if(format_support->sinkName[i] == 0xA)
                {
                    break;
                }
                i++;
            }
            // Fill remaining chars with zeros
            while(i < 14)
            {
                format_support->sinkName[i++] = '\0';
            }
            break;
        }
    }

    //-- Does the EDID have an extension block?
    if(   edid_data[EDID_OFFSET_NUMBER_OF_EXT_BLOCKS] > 0
       && edid_data[INTEL_HDMI_EDID_BLOCK_SIZE + 0] == 0x02 // CTA (CEA)
       && edid_data[INTEL_HDMI_EDID_BLOCK_SIZE + 1] == 0x03 // V3
      )
    {
        // Read CTA 861 V3 Extension block
        const uint8_t* extBlock = edid_data + INTEL_HDMI_EDID_BLOCK_SIZE;
        uint8_t start_of_DTD = extBlock[2];

        format_support->y444_supported = (extBlock[3] & CTA_EXT_Y444_SUPPORT_BIT) ? true : false;
        format_support->y422_supported = (extBlock[3] & CTA_EXT_Y422_SUPPORT_BIT) ? true : false;

        //-- Loop through the Data Blocks
        if (start_of_DTD > 4)
        {
            uint32_t dataBlockPtr = 4;

            while ( dataBlockPtr < start_of_DTD && dataBlockPtr < 0x7E )
            {
                uint8_t dataBlockType   = (extBlock[dataBlockPtr] & 0xE0) >> 5;
                uint8_t dataBlockLength = (extBlock[dataBlockPtr] & 0x1F);

                //--
                //-- Vendor-Specific Data Block
                //--
                if ( dataBlockType == EDID_VENDOR_SPECIFIC_DATA_BLOCK )
                {
                    //-- Look for the HF-VSDB data block that indicates HDMI 2.x support (IEEE OUI D8 5D C4, Version 01)
                    if (   extBlock[dataBlockPtr+1] == 0xD8
                        && extBlock[dataBlockPtr+2] == 0x5D
                        && extBlock[dataBlockPtr+3] == 0xC4
                        && extBlock[dataBlockPtr+4] == 0x01 )
                    {
                        format_support->max_tmds_char_rate = (uint32_t)(extBlock[dataBlockPtr+5]) * 5;

                        //-- Check for SCDC Present
                        format_support->scdc_present = (extBlock[dataBlockPtr+6] & CTA_HF_VSDB_SCDC_SUPPORT_BIT) ? true : false;

                        //-- Check for Max FRL rate
                        if(format_support->scdc_present)
                        {
                            format_support->max_frl_rate = (uint32_t)(extBlock[dataBlockPtr+7] >> 4) & 0xF;
                        }
                    }
                }
                dataBlockPtr += (dataBlockLength + 1);
            }
        } // if (start_of_DTD > 4)
    } // Read CTA 861 V3 Extension block

    intel_hdmi21_tx_update_sink_version(instance,format_support);

    return intel_hdmi_success;
}
