/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Hdmi21TxImplementation.h"
#include "intel_hdmi21_tx.h"
#include "intel_hdmi21_tx_edid.h"
#include "intel_hdmi21_tx_phy.h"
#include "intel_hdmi21_tx_cvo.h"
#include "HdmiTimings.h"

namespace SwApi
{

    std::shared_ptr<IHdmi21Tx> IHdmi21Tx::Create(Hapi::Hdmi21TxPtr spHdmi21Tx, Hapi::Hdmi21TxPhyPtr spHdmi21TxPhy)
    {
        return std::make_shared<Hdmi21Tx::Hdmi21TxImplementation>(spHdmi21Tx, spHdmi21TxPhy);
    }

    namespace Hdmi21Tx
    {

        Hdmi21TxImplementation::Hdmi21TxImplementation(Hapi::Hdmi21TxPtr spHdmi21Tx,  Hapi::Hdmi21TxPhyPtr spHdmi21TxPhy)
        : m_spHdmi21Tx(spHdmi21Tx)
        , m_spHdmi21TxPhy(spHdmi21TxPhy)
        , m_outFreqCallback(nullptr)
        {
    
        }

        void Hdmi21TxImplementation::Setup(ImageConfig defaultConfig)
        {   
            if (m_spHdmi21Tx)
            {
                intel_hdmi21_tx_enable(m_spHdmi21Tx->GetInstance(),false);

                m_sink_format_support._scdc_present = false;
                m_sink_format_support._max_frl_rate = 0;
                m_sink_format_support._max_tmds_char_rate = 0;
                m_sink_format_support._uhd_supported = false;
                m_sink_format_support._hd_supported = false;
                m_sink_format_support._y444_supported = false;
                m_sink_format_support._y422_supported = false;
                m_sink_format_support._ten_bpc_supported = false;
                for (int z=0; z<13; z++) {
                    m_sink_format_support._sinkName[z] = 0;
                }

                m_frl_rate = 0;
                m_prev_tx_hpd = 0;
                m_link_trained = false;
                m_output_image_config = defaultConfig;
                m_requested_output_image_config = defaultConfig;
                intel_hdmi21_tx_enable(m_spHdmi21Tx->GetInstance(),true);
            }
        }

        bool Hdmi21TxImplementation::EnableTx(bool state)
        {
            bool ret = false;

            if (m_spHdmi21Tx)
            {
                int hdmi_ret = intel_hdmi21_tx_enable(m_spHdmi21Tx->GetInstance(), state);
                ret = (hdmi_ret == intel_hdmi_success);
            }

            return ret;
        }

        ResolutionSupport Hdmi21TxImplementation::GetResolutionSupport()
        {
            return m_sink_format_support;
        }
        
        bool Hdmi21TxImplementation::HotplugDetected()
        {
            bool change_output_resolution = false;
            uint8_t tx_hpd = intel_hdmi21_tx_get_hotplug_detect(m_spHdmi21Tx->GetInstance());

            if (tx_hpd && (tx_hpd != m_prev_tx_hpd)) {
                printf("Hotplug Detected\n");
                
                int edid_read_fail = 1;
                uint8_t valid = 0;
                uint32_t edid_size;

                intel_hdmi_sink_format_support_t small_format_support;
                uint8_t edid_data[2*EDID_BLOCK_SIZE] = {0};
                int re_try_count = 0;

                while ((edid_read_fail > 0) && (re_try_count < 5)) {

                    edid_read_fail = intel_hdmi21_tx_edid_get_sink_data(m_spHdmi21Tx->GetInstance(), edid_data, sizeof(edid_data), &valid, &edid_size);
                    if (edid_read_fail == intel_hdmi_success) {
                        if (valid > 0) {
                            
                            intel_hdmi21_tx_edid_get_sink_support(m_spHdmi21Tx->GetInstance(), edid_data, &small_format_support);
                            edid_read_fail = CheckHdmiEdid(edid_data, &edid_data[EDID_BLOCK_SIZE], &m_sink_format_support);
                        } else {
                            edid_read_fail = 101;
                        }
                    }
                    re_try_count++;
                }
        
                if (edid_read_fail == 0) {

                    printf("\nHDMI Tx Hot-plug\n\tSink name          = ");
                    
                    for (int z=0; z<13; z++) {
                        printf("%c", m_sink_format_support._sinkName[z]);
                    }
                    printf("\n");
                    printf("\t8K UHD Support     = %d\n", (m_sink_format_support._uhd8k_supported ? 1 : 0));
                    printf("\tUHD Support        = %d\n", (m_sink_format_support._uhd_supported ? 1 : 0));
                    printf("\tHD Support         = %d\n", (m_sink_format_support._hd_supported ? 1 : 0));
                    printf("\tY444 Support       = %d\n", (m_sink_format_support._y444_supported ? 1 : 0));
                    printf("\tY422 Support       = %d\n", (m_sink_format_support._y422_supported ? 1 : 0));
                    printf("\t10 bit Support     = %d\n", (m_sink_format_support._ten_bpc_supported ? 1 : 0));
                    printf("\tMax TMDS char rate = %d\n", m_sink_format_support._max_tmds_char_rate);
                    printf("\tSCDC present       = %d\n", (m_sink_format_support._scdc_present ? 1 : 0));
                    printf("\tMax FRL rate       = %d\n", m_sink_format_support._max_frl_rate);
                    m_frl_rate = m_sink_format_support._max_frl_rate;

                } else {
                    printf("\nHDMI Tx Hot-plug failure (%d), please disconnect and reconnect the HDMI TX cable\n", edid_read_fail);
                    m_frl_rate = 0;
                }

                if (m_frl_rate > 0) {
                    m_link_trained = HdmiFrlLinkTrain(m_spHdmi21Tx->GetInstance(), m_frl_rate, true);
                    m_sink_format_support._max_frl_rate = m_frl_rate;
                } else {
                    m_link_trained = false;
                }

                change_output_resolution = true;       // This will trigger a call to set_output_format and set_hdmi_output within which triggers a resend of the SCDC data         hdmi_tx_active_at_least_once = true;
            }
            m_prev_tx_hpd = tx_hpd;

            return change_output_resolution;
        }       
        
        bool Hdmi21TxImplementation::SetVideoStandard(const VideoStandard& video_standard)
        {
            SetHdmiOutput(m_spHdmi21Tx->GetInstance(), m_spHdmi21TxPhy->GetInstance(), video_standard);
            return true;
        }

        bool Hdmi21TxImplementation::CheckLinkTrained()
        {
            if (m_link_trained) 
            {
                intel_hdmi21_tx_link_training_state_t tx_lts = intel_hdmi21_tx_poll(m_spHdmi21Tx->GetInstance());
                if (tx_lts != link_training_LTSP) 
                { 
                    printf("%s@%d - Not trained\n",__FUNCTION__,__LINE__);
                    m_link_trained = false;
                } 
            }
            return m_link_trained;
        }

        void Hdmi21TxImplementation::SetOutFreqCallback(OutFreqCallback outFreqCallback)
        {
            m_outFreqCallback = outFreqCallback;
        }
        
        int Hdmi21TxImplementation::CheckHdmiEdidChecksum(uint8_t* edidBlockData)
        {

            uint8_t sum = 0;

            for (int byteLoop = 0; byteLoop < EDID_BLOCK_SIZE; byteLoop++)
            {
                sum += edidBlockData[byteLoop];
            }
            if (sum)
            {
                return 1;
            }

            return 0;
        }


        int Hdmi21TxImplementation::CheckHdmiEdid(uint8_t* edidBlock0Data, uint8_t* extBlockData, ResolutionSupport *formatSupport)
        {
            bool      extBlockPresent;

            uint8_t dataBlockStart;
            uint8_t dataBlockType;
            uint8_t dataBlockLength;

            uint8_t nameByte;

            uint8_t edidIndex;
            
            uint8_t start_of_DTD;

            bool      uhdVicCodeSeen = false;
            bool      hfVsdbSeen    = false;
            
            bool      nameLfSeen     = false;

            //-- Default to indicating no supported formats.
            formatSupport->_sinkName[0]        = 0;
            formatSupport->_y444_supported     = false;
            formatSupport->_y422_supported     = false;
            formatSupport->_hd_supported       = false;
            formatSupport->_uhd_supported      = false;
            formatSupport->_uhd8k_supported    = false;
            formatSupport->_ten_bpc_supported  = false;
            formatSupport->_scdc_present       = false;
            formatSupport->_max_frl_rate       = 0;
            formatSupport->_max_tmds_char_rate = 0;
            formatSupport->_vic_codes.clear();

            //-- Is block0 a valid EDID block? Look for 0x00FFFFFFFFFFFF00 header and version 1.3 only.
            if (   (edidBlock0Data[0] != 0x00)
                || (edidBlock0Data[1] != 0xFF)
                || (edidBlock0Data[2] != 0xFF)
                || (edidBlock0Data[3] != 0xFF)
                || (edidBlock0Data[4] != 0xFF)
                || (edidBlock0Data[5] != 0xFF)
                || (edidBlock0Data[6] != 0xFF)
                || (edidBlock0Data[7] != 0x00) ) {
                return EDID_ERROR_INVALID_BLK0_HEADER;
            }

            //-- EDID must be version 1.3
            if ((edidBlock0Data[EDID_INDEX_VER_MAJOR] != 1) || (edidBlock0Data[EDID_INDEX_VER_MINOR] != 3)) {
                return EDID_ERROR_VERSION_NOT_V1_3;
            }

            //-- Extract the name of the sink monitor from a Monitor Descriptor Block.
            //-- Loop through the four Descriptor Block positions looking for this.
            for (uint8_t startOfDescriptor  = EDID_INDEX_DESCRIPTOR1_START;
                            startOfDescriptor <= EDID_INDEX_DESCRIPTOR4_START;
                            startOfDescriptor += EDID_INDEX_DESCRIPTOR_SIZE    ) {
                //-- First five bytes are set to 0x00FC000000 (little-endian) to indicate that display name is encoded
                //-- in a Monitor Description Block
                if (    (edidBlock0Data[startOfDescriptor+0] == 0x00)
                        && (edidBlock0Data[startOfDescriptor+1] == 0x00)
                        && (edidBlock0Data[startOfDescriptor+2] == 0x00)
                        && (edidBlock0Data[startOfDescriptor+3] == 0xFC)
                        && (edidBlock0Data[startOfDescriptor+4] == 0x00) ) {
                    //-- Extract the characters representing the display name
                    for (unsigned int byteOffset = 0; byteOffset < EDID_INDEX_MDB_NAME_TEXT_LENGTH; byteOffset++) {
                        edidIndex = startOfDescriptor+byteOffset+EDID_INDEX_MDB_NAME_TEXT_START;

                        //-- Don't allow access outside the EDID data block
                        nameByte = (edidIndex < EDID_BLOCK_SIZE) ? edidBlock0Data[edidIndex] : 0x0;

                        //-- Only the characters before a LineFeed are valid - apply null after that
                        nameLfSeen = (nameByte==0xA) ? true : nameLfSeen;

                        nameByte = nameLfSeen ? 0x0 : nameByte;

                        //-- Check string length of stored name
                        if (byteOffset < (sizeof(formatSupport->_sinkName)/sizeof(formatSupport->_sinkName[0]))) {
                        formatSupport->_sinkName[byteOffset] = (nameByte < 0x20) ? 0x0 : nameByte;
                        }
                    }
                }
            }

            //-- Does the EDID have an extension block?
            extBlockPresent = (edidBlock0Data[EDID_INDEX_EXT_BLOCK_COUNT] > 0);

            //-- If present, check the checksum on the extension block.
            if (extBlockPresent) {

                //--
                //-- From CEA EDID Timing Extension v3 definition:
                //--
                //-- Byte sequence
                //--     00: Extension tag (which kind of extension block this is); 02h for CEA EDID
                //--     01: Revision number (Version number); 03h for Version 3
                //--     02: Byte number (decimal) within this block where the 18-byte DTDs begin. If no non-DTD data is present 
                //--         in this extension block, the value should be set to 04h (the byte after next). If set to 00h,
                //--         there are no DTDs present in this block and no non-DTD data.
                //--     03: Number of Native DTDs present, other Version 2+ information
                //--           bit 7: 1 if display supports underscan, 0 if not
                //--           bit 6: 1 if display supports basic audio, 0 if not
                //--           bit 5: 1 if display supports YCbCr 4:4:4, 0 if not
                //--           bit 4: 1 if display supports YCbCr 4:2:2, 0 if not
                //--           bit 3..0: total number of native formats in the DTDs included in this block
                //--
                
                //-- Only version 3 CEA extension block is supported.
                if (extBlockData[EDID_INDEX_EXT_TAG] != EDID_CEA_TAG_ID) {
                    return EDID_ERROR_EXT_BLK_NOT_CEA;
                }
                if (extBlockData[EDID_INDEX_EXT_REV] != EDID_CEA_REVISION3) {
                    return EDID_ERROR_EXT_BLK_NOT_V3;
                }

                formatSupport->_y444_supported = ((extBlockData[EDID_INDEX_EXT_CEA_SUPPORT] & 0x20)>>5)==1;
                formatSupport->_y422_supported = ((extBlockData[EDID_INDEX_EXT_CEA_SUPPORT] & 0x10)>>4)==1;

                //-- Is there a HF-VSDB present to signal HDMI 2.0 support or a Video Data Block present
                //-- with the necessary VIC codes to indicate HD and UHD support?
                //-- Need to search through for any VSDBs - these will sit below any DTD blocks in the
                //-- EDID. Therefore, first check is that there is provision for data blocks below
                //-- the DTDs.
                start_of_DTD = extBlockData[EDID_INDEX_EXT_DTD_START];

                //-- DTD must start within the EDID block
                if (start_of_DTD >= EDID_BLOCK_SIZE) {
                    return EDID_ERROR_EXT_BLK_PTR_ERROR;
                }

                //-- Loop through the Data Blocks but check that start of DTD indicates having space for them
                if (start_of_DTD > EDID_INDEX_EXT_DB_START) {
                    dataBlockStart = EDID_INDEX_EXT_DB_START;

                    //-- Must stay within the region below the DTD and not go outside the EDID block
                    while (   (dataBlockStart < start_of_DTD)
                            && (dataBlockStart < EDID_BLOCK_SIZE) ) {
                        //-- First byte in a Data Block encodes type and length
                        //--      bit 7..5: Block Type Tag (1 is audio, 2 is video, 3 is vendor specific, 4 is speaker
                        //--                allocation, all other values Reserved) 
                        //--      bit 4..0: Total number of bytes in this block following this byte
                        dataBlockType   = (extBlockData[dataBlockStart] & 0xE0)>>5;
                        dataBlockLength = (extBlockData[dataBlockStart] & 0x1F); //-- Max length of 31bytes

                        //-- Sanity check on the indicated block length
                        if ((dataBlockStart+dataBlockLength) >= EDID_BLOCK_SIZE) {
                            return EDID_ERROR_EXT_BLK_PTR_ERROR;
                        }
                        
                        //----------------------------------------------------------------------------------------------------
                        //--
                        //--                                     Video Data Block
                        //--
                        //-- '''Video Data Blocks''' will contain one or more 1-byte Short Video Descriptors (SVDs).  They are 
                        //-- decoded as follows:
                        //-- bit 7: 1 to designate that this should be considered a "native" resolution, 0 for non-native
                        //-- bit 6..0: index value to a table of standard resolutions/timings from CEA/EIA-861:
                        //--
                        if ( dataBlockType == EDID_VIDEO_DATA_BLOCK ) {
                            //-- Loop through looking for the VIC codes of interest (HD and UHD).
                            //-- Note that we only loop over the indicated block length and this
                            //-- has been verified above.
                            

                            for(int byteLoop = 1 ; byteLoop <= dataBlockLength; byteLoop++)
                            {
                                const uint8_t vic_raw = extBlockData[dataBlockStart+byteLoop];
                                const uint8_t vic_mask = (vic_raw > 192) ? 0xff : 0x7f;
                                const uint8_t vic = vic_raw & vic_mask;

                                switch(vic)
                                {
                                    case EDID_HD_VIC_CODE:
                                        formatSupport->_hd_supported = true;
                                    break;
                                    case EDID_UHD_VIC_CODE:
                                        uhdVicCodeSeen = true;
                                    break;
                                    case EDID_UHD8K30_VIC_CODE:                             
                                    case EDID_UHD8K60_VIC_CODE:
                                        formatSupport->_uhd8k_supported = true;
                                    break;
                                    default:
                                    break;
                                };

                                formatSupport->_vic_codes.push_back(vic);
                            }
                        }
                        //----------------------------------------------------------------------------------------------------

                        //----------------------------------------------------------------------------------------------------
                        //--
                        //--                                Vendor-Specific Data Block
                        //--
                        //-- Refer to HDMI Specification 2.0a Table 10-6 and HDMI Specification 1.3a Table 8-6 for the details of this block.
                        //--
                        if (   (dataBlockType == EDID_VENDOR_SPECIFIC_DATA_BLOCK)
                            && (dataBlockLength >= EDID_INDEX_EXT_HFVSDB_MIN_LENGTH)   ) {
                            //-- Look for the HF-VSDB data block that indicates HDMI 2.0 support (and, for our purposes, 4k60).
                            if (   (extBlockData[dataBlockStart+1] == 0xD8)
                                && (extBlockData[dataBlockStart+2] == 0x5D)
                                && (extBlockData[dataBlockStart+3] == 0xC4)
                                && (extBlockData[dataBlockStart+4] == 0x01) ) {
                                //-- Must have at least 600MHz TMDS Character Rate
                                if (extBlockData[dataBlockStart+5] >= 600/5) {
                                    hfVsdbSeen = true;
                                }
                                formatSupport->_max_tmds_char_rate = (uint32_t)(extBlockData[dataBlockStart+5]) * 5;
                                //-- Check for SCDC Present
                                formatSupport->_scdc_present = (extBlockData[dataBlockStart+6] & EDID_HF_VSDB_SCDC_SUPPORT_BIT) ? true : false;
                                //-- Check for Max FRL rate
                                if (formatSupport->_scdc_present) {
                                    formatSupport->_max_frl_rate = (uint32_t)(extBlockData[dataBlockStart+7] >> 4) & 0xF;
                                }
                            }
                        }   
                        
                        if (   (dataBlockType == EDID_VENDOR_SPECIFIC_DATA_BLOCK)
                            && (dataBlockLength >= EDID_INDEX_EXT_VSDB_MIN_LENGTH)   ) {
                            //-- Look for VSDB data block that defines colour depth
                            if (   (extBlockData[dataBlockStart+1] == 0x03)
                                && (extBlockData[dataBlockStart+2] == 0x0C)
                                && (extBlockData[dataBlockStart+3] == 0x00) ) {
                                //-- Is 10 bpc supported?
                                if ((extBlockData[dataBlockStart+6] & 0x70) > 0) {
                                    formatSupport->_ten_bpc_supported = true;
                                }
                            }
                        }

                        // Check YCbCr 420 blocks for 8K support
                        if ( dataBlockType == EDID_USE_EXTENDED_TAG_DATA_BLOCK ) {
                            const auto extBlockTypeTag = extBlockData[dataBlockStart+1];

                            if(extBlockTypeTag == EDID_EXTENDED_BLOCK_TYPE_YCbCr420_VIDEO) // YCbCr 4:2:0 Video
                            {
                                for (int  byteLoop=2; byteLoop <= dataBlockLength; byteLoop++) {
                                    switch(extBlockData[dataBlockStart+byteLoop])
                                    {
                                        case EDID_UHD8K60_VIC_CODE:
                                        case EDID_UHD8K30_VIC_CODE:
                                            formatSupport->_uhd8k_supported = true;
                                        default:
                                        break;
                                    };
                                }                                
                            }
                        }

                        //----------------------------------------------------------------------------------------------------
                        //-- Already checked that adding the block length (+1) doesn't take us outside the EDID block
                        //-- Add one to pointer as the block length value does not include the first byte (header)
                        dataBlockStart += dataBlockLength;
                        dataBlockStart += 1;
                    }
                }

                formatSupport->_uhd_supported = uhdVicCodeSeen && hfVsdbSeen;
            }

            return 0;
        }        

        void Hdmi21TxImplementation::SetHdmiOutput(intel_hdmi21_tx_instance_t* tx_core, intel_hdmi21_tx_phy_instance_t* tx_phy, ImageConfig output_image_config)
        {
            const cvo_params_t* new_timing_config;
            uint32_t avi_pckt_data[15];
            long txclk_freq = 3375000; // Default to 480p30 configuration
            int vic_code = 3; // Default to 480p30 configuration
            intel_hdmi_color_depth_t color_depth = (output_image_config.ColourDepth() == TColourDepth::BPC10) ? intel_hdmi_color_depth_bpc_10 : intel_hdmi_color_depth_bpc_8;
            uint32_t colorimetry = output_image_config.Colourimetry() & 0x3;
            uint32_t extended_colorimetry = (output_image_config.Colourimetry() >> 2) & 0x7;
            uint32_t quantization = output_image_config.ColourRange() & 0x3;
            uint8_t enable_scrambling = 0;
            intel_hdmi_tmds_ratio_t tmds_ratio = intel_hdmi_tmds_ratio_one_over_10;
            
            intel_hdmi_color_space_t color_space;
            if (output_image_config.ColourSpace() == TColourSpace::Y420) {
                color_space = intel_hdmi_color_space_yuv420;
            } else {
                if (output_image_config.ColourSpace() == TColourSpace::Y422) {
                    color_space = intel_hdmi_color_space_yuv422;
                } else {
                    if (output_image_config.ColourSpace() == TColourSpace::Y444) {
                        color_space = intel_hdmi_color_space_yuv444;
                    } else {
                        color_space = intel_hdmi_color_space_rgb444;
                    }
                }
            }

            if (output_image_config.Width() == 7680) {
                if (output_image_config.ColourSpace() == TColourSpace::Y420) {
                    new_timing_config = &CVO_4320P_420_MODE;
                    if (output_image_config.FrameRate() == 3000) {
                        txclk_freq = 74250000;
                        vic_code = 196; 
                    } else {
                        txclk_freq = 148500000;
                        vic_code = 199;
                    }
                } else {
                    new_timing_config = &CVO_4320P_MODE;
                    txclk_freq = 148500000;
                    vic_code = 196; 
                }
            } else {
                if (output_image_config.Width() == 3840) {
                    if (output_image_config.ColourSpace() == TColourSpace::Y420) {
                        new_timing_config = &CVO_2160P_420_MODE;
                        if (output_image_config.FrameRate() == 3000) {
                        txclk_freq = 18562500;
                        vic_code = 95;
                        } else {
                        txclk_freq = 37125000;
                        vic_code = 97;
                        }
                    } else {
                        new_timing_config = &CVO_2160P_MODE;
                        if (output_image_config.FrameRate() == 3000) {
                            txclk_freq = 37125000;
                            vic_code = 95;
                        }
                        else if (output_image_config.FrameRate() == 6000){
                            txclk_freq = 74250000;
                            vic_code = 97;
                            enable_scrambling = 1;
                            tmds_ratio = intel_hdmi_tmds_ratio_one_over_40;
                        }
                        else if (output_image_config.FrameRate() == 12000){
                            txclk_freq = 148500000;
                            vic_code = 118;
                            enable_scrambling = 1;
                            tmds_ratio = intel_hdmi_tmds_ratio_one_over_40;
                        }                        
                    }
                } else {
                    if (output_image_config.Width() == 1920) {
                        if (output_image_config.Interlaced()) {
                            new_timing_config = &CVO_1080I_MODE;
                            txclk_freq = 9281250;
                            vic_code = 5;
                        } else {
                            new_timing_config = &CVO_1080P_MODE;
                            if (output_image_config.FrameRate() == 3000) {
                                txclk_freq = 9281250; 
                                vic_code = 34;
                            } else {
                                txclk_freq = 18562500;
                                vic_code = 16;
                            }
                        }
                    } else {
                        new_timing_config = &CVO_480P_MODE;
                        txclk_freq = 3375000;
                        vic_code = 3;
                    }
                }
            }
            
            if (color_depth == intel_hdmi_color_depth_bpc_10) {
                txclk_freq = (txclk_freq * 10) / 8;
            }
            
            for (int z=0; z<15; z++) {
                avi_pckt_data[z] = 0;
            }
            avi_pckt_data[1] = (color_space << 5) | 0x02;
            avi_pckt_data[2] = (colorimetry << 6) | 0x28; 
            avi_pckt_data[3] = (extended_colorimetry << 4) | (quantization << 2);
            avi_pckt_data[4] = vic_code;
            avi_pckt_data[8] = (output_image_config.Height() + 1) & 0xFF;
            avi_pckt_data[9] = ((output_image_config.Height() + 1) >> 8) & 0xFF;
            avi_pckt_data[12] = (output_image_config.Width() + 1) & 0xFF;
            avi_pckt_data[13] = ((output_image_config.Width() + 1) >> 8) & 0xFF;
            int checksum = 145;
            for (int z=1; z<15; z++) {
                checksum += avi_pckt_data[z];
            }
            checksum = 256 - (checksum & 0xFF);
            avi_pckt_data[0] = checksum;
            
            if (m_frl_rate == 0) {
                //TMDS setup
                printf("TMDS setup\n");
                txclk_freq = txclk_freq * PIXEL_IN_PARALLEL;
                int tx_tmds_freq = txclk_freq / 100;
                unsigned char out5_divider = 0;
                if ((tmds_ratio == intel_hdmi_tmds_ratio_one_over_40) && (enable_scrambling == 1)) {
                    out5_divider = 4;
                }
                intel_hdmi21_tx_set_frl_rate(tx_core, 0);
                intel_hdmi21_tx_phy_xcvr_pll_reset(tx_phy, 0);
                
                if(Hdmi21TxImplementation::m_outFreqCallback)
                {
                    m_outFreqCallback(txclk_freq, out5_divider,PIXEL_IN_PARALLEL);
                }

                intel_hdmi21_tx_phy_xcvr_pll_reset(tx_phy, 1);
                intel_hdmi21_tx_set_tmds_config(tx_core, enable_scrambling, tmds_ratio);
                intel_hdmi21_tx_phy_set_tmds_freq(tx_phy, tx_tmds_freq);
                intel_hdmi21_tx_reconfig(tx_core, 0);
            } else {
                //FRL setup
                printf("FRL setup\n");
                int tx_tmds_freq = txclk_freq / 100;
                if(Hdmi21TxImplementation::m_outFreqCallback)
                {
                    m_outFreqCallback(txclk_freq, 0 ,0);
                }

                intel_hdmi21_tx_phy_set_tmds_freq(tx_phy, tx_tmds_freq);
            }
            
            intel_hdmi21_tx_set_dvi_mode(tx_core, 0);
            intel_hdmi21_tx_set_color_space(tx_core, color_space);
            intel_hdmi21_tx_set_color_depth(tx_core, color_depth);
            intel_hdmi21_tx_set_output_mode(tx_core, 0, new_timing_config, 0, 0, 0, 0);
            intel_hdmi21_tx_enable_avi_infoframe(tx_core, 1);
            intel_hdmi21_tx_avi_packet_data(tx_core, avi_pckt_data);

            m_pCurrentTiming = new_timing_config;
        }

        bool Hdmi21TxImplementation::HdmiFrlLinkTrain(intel_hdmi21_tx_instance_t* tx_core, int &frl_rate, bool enable_stdout)
        {
            if (frl_rate > 0) {
                //FRL link setup
                intel_hdmi21_tx_link_training_state_t tx_lts;
                intel_hdmi21_tx_link_training_state_t tx_lts_prev;
                intel_hdmi21_tx_set_frl_rate(tx_core, frl_rate);
                intel_hdmi21_tx_reconfig(tx_core, frl_rate);
                int loop_count = 0;
                tx_lts_prev = intel_hdmi21_tx_poll(tx_core);
                do {
                    tx_lts = intel_hdmi21_tx_poll(tx_core);
                    if (tx_lts != tx_lts_prev) {
                        loop_count = 0;
                    } else {
                        loop_count++;
                    }
                    tx_lts_prev = tx_lts;
                } while((tx_lts != link_training_LTSP) && (tx_lts != link_training_LTSL) && (loop_count < 2000000));
                if (tx_lts == link_training_LTSP) {
                    frl_rate = tx_core->frl_rate;
                    printf("\tHDMI TX completed link training at FRL rate %d\n", frl_rate);
                    intel_hdmi21_tx_enable(tx_core, 1);
                    return true;
                } else {
                    frl_rate = 0;
                    if (tx_lts == link_training_LTSL) {
                        printf("\tHDMI TX link training failed at all FRL rates, reverting to TMDS mode\n");
                    } else {
                        printf("\tHDMI TX link training failed in an unexpected way\n\tHDMI TX will revert to TMDS mode, but may not display correctly\n");
                    }
                    intel_hdmi21_tx_enable(tx_core, 1);
                    return false;
                }
            } else {
                intel_hdmi21_tx_set_frl_rate(tx_core, 0);
                return false;
            }
        }

        void Hdmi21TxImplementation::Debug() const
        {
            static constexpr uint8_t INTEL_HDMI_COMMON_SCDC_I2C_ADDR = 0xA8;
            auto tx_core = m_spHdmi21Tx->GetInstance();

            auto hdmi_tx_scdc_read = [tx_core](const uint8_t reg)->uint32_t{
                const auto rv = intel_hdmi_common_i2c_read_extended(&(tx_core->i2c_instance), INTEL_HDMI_COMMON_SCDC_I2C_ADDR >> 1, reg);
                return static_cast<uint32_t>(rv);
            };            

            auto print_character_errors = [hdmi_tx_scdc_read, tx_core](const uint32_t lane, const uint32_t reg_h, const uint32_t reg_l){
                const auto rv0 = hdmi_tx_scdc_read(reg_l);
                const auto rv1 = hdmi_tx_scdc_read(reg_h);
                printf("Lane: %d Valid: 0x%x ", lane, (rv1 >> 7) & 0x1);
                printf("Errors: %d\n", ((rv1 & 0x7f) << 8) | (rv0 & 0xff));
            };

            print_character_errors(0, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_0_H, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_0_L);
            print_character_errors(1, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_1_H, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_1_L);
            print_character_errors(2, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_2_H, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_2_L);
            print_character_errors(3, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_3_H, INTEL_HDMI_COMMON_SCDC_ERROR_DETECT_3_L);

            const auto rv0 = hdmi_tx_scdc_read(INTEL_HDMI_COMMON_SCDC_ERROR_COUNT_L);
            const auto rv1 = hdmi_tx_scdc_read(INTEL_HDMI_COMMON_SCDC_ERROR_COUNT_H);

            printf("RS_C    Valid: 0x%x ", (rv1 >> 7) & 0x1);
            printf("Errors: %d\n", ((rv1 & 0x7f) << 8) | (rv0 & 0xff));            
        }
    }
}