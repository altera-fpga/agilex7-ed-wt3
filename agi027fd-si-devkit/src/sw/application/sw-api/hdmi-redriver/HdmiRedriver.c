/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "HdmiRedriver.h"
#include <stdio.h>


void hdmi_redriver_init(intel_hdmi_common_i2c_instance_t* instance)
{
   unsigned char RDEXT  = 0x08; // LEVEL 1
   unsigned char EQx    = 0x04; // LEVEL 1
   unsigned char VOD    = 0xa8+7;
   unsigned char VOD_DB = 0x00;
   unsigned char SD_TH  = 0x00;

   uint32_t addr = 0xCE; // TX

   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x06, 0x18); // - SLAVE REGISTER CONTROL
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x08, 0x08); // - SET Override RDEXT

   // Read Device ID
   HDMI_REDRIVER_DEBUG_PRINTF("HDMIRedriver: DS125BR820 TX = %02X\n",  intel_hdmi_common_i2c_read_extended(instance, addr >> 1 , 0x51));

   // Channel B
   int32_t i=14;
   while (i<43){
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, RDEXT);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, EQx);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, VOD);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, VOD_DB);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, SD_TH);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, 0); //RESERVED = 00
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, 0); //RESERVED = 00
   }

   // Channel A
   i=0x2b;
   while (i<0x45){
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, RDEXT);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, EQx);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, VOD);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, VOD_DB);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, SD_TH);
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, 0); //RESERVED = 00
      intel_hdmi_common_i2c_write_extended (instance, addr >> 1, i++, 0); //RESERVED = 00
   }

   RDEXT  = 0x0C; // LEVEL 1
   EQx    = 0x04; // LEVEL 1
   VOD    = 0xa8+5;
   VOD_DB = 0x00;
   SD_TH  = 0x0C;
   addr   = 0xCC;

   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x06, 0x18); // - SLAVE REGISTER CONTROL
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x08, 0x08); // - SET PWDN

   // Read Device ID
   HDMI_REDRIVER_DEBUG_PRINTF("HDMIRedriver:: DS125BR820 RX = %02X\n",  intel_hdmi_common_i2c_read_extended(instance, addr >> 1 , 0x51));
   
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x0e, RDEXT);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x0f, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x15, RDEXT);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x16, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x17, VOD);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x18, VOD_DB);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x19, SD_TH);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x1C, RDEXT);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x1D, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x23, RDEXT);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x24, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x25, VOD);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x26, VOD_DB);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x27, SD_TH);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x2B, RDEXT);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x2C, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x2D, VOD);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x2E, VOD_DB);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x2F, SD_TH);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x34, VOD);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x35, VOD_DB);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x36, SD_TH);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x39, RDEXT);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x3A, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x3B, VOD);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x3C, VOD_DB);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x3D, SD_TH);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x41, EQx);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x42, VOD);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x43, VOD_DB);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x44, SD_TH);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x5E, 0x07);
   intel_hdmi_common_i2c_write_extended (instance, addr >> 1, 0x5f, 0xfc);

   unsigned int status = i2c_read_reg(instance, 0x4);
   i2c_write_reg(instance, 0x4, 0x1C);
   status = status & 0x1F; 
   if ((status > 3) || ((status & 0x1) == 0)) {
        HDMI_REDRIVER_DEBUG_PRINTF("HDMIRedriver: failed, exiting\n");
   } else {
        HDMI_REDRIVER_DEBUG_PRINTF("HDMIRedriver: Success\n");
   }
}