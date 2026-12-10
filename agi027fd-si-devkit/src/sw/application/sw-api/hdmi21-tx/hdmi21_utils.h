/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#ifndef __HDMI21_TX_UTILS_H__
#define __HDMI21_TX_UTILS_H__

#include <vector>
#include "intel_hdmi21_tx.h"
#include "intel_hdmi21_tx_phy.h"
#include "intel_hdmi21_tx_edid.h"

//number of HDMI pixels per clock on the vid interface
#define PIXEL_IN_PARALLEL                   8

//-- Return codes from checker function
#define EDID_ERROR_EXT_BLK_PTR_ERROR       (0x10007)

//-- HDMI 2.0 Data Block definitions
#define EDID_VIDEO_DATA_BLOCK              2
#define EDID_VENDOR_SPECIFIC_DATA_BLOCK    3
#define EDID_USE_EXTENDED_TAG_DATA_BLOCK   7

#define EDID_EXTENDED_BLOCK_TYPE_YCbCr420_VIDEO 0x0e

//-- EDID split in to 128byte blocks
#define EDID_BLOCK_SIZE                    128

//-- Identify CEA-861 extension block
#define EDID_CEA_TAG_ID                    2
#define EDID_CEA_REVISION3                 3

//-- VIC codes of interest
#define EDID_HD_VIC_CODE                   16
#define EDID_UHD_VIC_CODE                  97
#define EDID_UHD8K30_VIC_CODE              196
#define EDID_UHD8K60_VIC_CODE              199

//-- Basic EDID entry indices
#define EDID_INDEX_VER_MAJOR               18
#define EDID_INDEX_VER_MINOR               19

//-- CEA extensions
#define EDID_INDEX_EXT_TAG                 0
#define EDID_INDEX_EXT_REV                 1
#define EDID_INDEX_EXT_DTD_START           2
#define EDID_INDEX_EXT_CEA_SUPPORT         3
#define EDID_INDEX_EXT_DB_START            4

//-- Four descriptor blocks (1 to 4) of fixed size
#define EDID_INDEX_DESCRIPTOR1_START       54
#define EDID_INDEX_DESCRIPTOR4_START       108
#define EDID_INDEX_DESCRIPTOR_SIZE         18

//-- Monitor Descriptor
#define EDID_INDEX_MDB_NAME_TEXT_START     5
#define EDID_INDEX_MDB_NAME_TEXT_LENGTH    (EDID_INDEX_DESCRIPTOR_SIZE-EDID_INDEX_MDB_NAME_TEXT_START)

//-- Minimum length of the VSDB that we parse
#define EDID_INDEX_EXT_VSDB_MIN_LENGTH     5
#define EDID_INDEX_EXT_HFVSDB_MIN_LENGTH   7

//-- Last two bytes in EDID are extension block count and checksum
#define EDID_INDEX_EXT_BLOCK_COUNT         126
#define EDID_INDEX_BLOCK_CHECKSUM          127

#define EDID_HF_VSDB_SCDC_SUPPORT_BIT     (1<<7)


struct ResolutionSupport
{
    uint8_t _sinkName[13];
    bool    _uhd8k_supported;
    bool    _uhd_supported;
    bool    _hd_supported;
    bool    _y444_supported;
    bool    _y422_supported;
    bool    _ten_bpc_supported;
    bool    _scdc_present;
   uint32_t _max_frl_rate;
   uint32_t _max_tmds_char_rate;
   std::vector<uint8_t> _vic_codes;
} ;


static const cvo_params_t CVO_4320P_MODE        = { false, false,  7680,   4320,    0,    552,176,1320,   16, 20, 80,      0, 0,  0,           65,    0,   0, 0,   10,   0,   true, true };
static const cvo_params_t CVO_4320P_420_MODE    = { false, false,  3840,   4320,    0,    276, 88, 660,   16, 20, 80,      0, 0,  0,           65,    0,   0, 0,   10,   0,   true, true };
static const cvo_params_t CVO_2160P_420_MODE    = { false, false,  1920,   2160,    0,     88, 44, 280,    8, 10, 90,      0, 0,  0,           84,    0,   0, 0,   20,   0,   true, true };
static const cvo_params_t CVO_2160P_MODE        = { false, false,  3840,   2160,    0,    176, 88, 560,    8, 10, 90,      0, 0,  0,           84,    0,   0, 0,   20,   0,   true, true };
static const cvo_params_t CVO_1080P_MODE        = { false, false,  1920,   1080,    0,     88, 44, 280,    4,  5, 45,      0, 0,  0,           42,    0,   0, 0,   10,   0,   true, true }; 
static const cvo_params_t CVO_1080I_MODE        = {  true, false,  1920,    540,  540,     88, 44, 280,    2,  5, 22,      2, 5, 23,           22,  562, 564, 2,   10, 562,   true, true };
static const cvo_params_t CVO_480P_MODE         = { false, false,   720,    480,    0,     16, 62, 138,    9,  6, 45,      0, 0,  0,           43,    0,   0, 0,   10,   0,  false,false };

int check_hdmi_edid_checksum(uint8_t* edidBlockData);

int check_hdmi_edid(uint8_t* edidBlock0Data, uint8_t* extBlockData, ResolutionSupport *formatSupport);

#endif /* __HDMI21_TX_UTILS_H__ */