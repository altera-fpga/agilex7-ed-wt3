/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Si5391.h"
#include <stdio.h>
#include "intel_hdmi21_common_i2c.h" 

int set_si5391b_initial(intel_hdmi_common_i2c_instance_t *i2c)
{
    uint8_t addr = 0x76;

    SI5391B_DEBUG_PRINTF("SI5391B: Configure SI5391 to base condition: all outputs set to 100MHz, apart from out 5 and out 6 which are set to 148.5MHz\n");
    SI5391B_DEBUG_PRINTF("SI5391B: Preamble\n");
    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page B\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0xB);
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x24, 0xC0);
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x25, 0x00);
    usleep(300000);

    unsigned char current_page = 0xB;

    for (int p=0; p<SI5391_REG_CONFIG_NUM_REGS; p++) {
        if (si5391_init_registers[p].page != current_page) {
            SI5391B_DEBUG_PRINTF("SI5391B: Write to Page %x\n", si5391_init_registers[p].page);
            intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, si5391_init_registers[p].page);
            current_page = si5391_init_registers[p].page;
        }
        intel_hdmi_common_i2c_write_extended(i2c, addr, si5391_init_registers[p].address, si5391_init_registers[p].value);
    }
   
    SI5391B_DEBUG_PRINTF("SI5391B: Post-amble\n");
    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page B\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0xB);
    SI5391B_DEBUG_PRINTF("SI5391B: Write to 0x0B24 to 0xC3\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x24, 0xC3);
    SI5391B_DEBUG_PRINTF("SI5391B: Write to 0x0B25 to 0xC2\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x25, 0x02);

    int fail = 0;
    unsigned int status = i2c_read_reg(i2c, 0x4);
    i2c_write_reg(i2c, 0x4, 0x1C);
    status = status & 0x1F; 
    if ((status > 3) || ((status & 0x1) == 0)) {
        fail = 1;
    } 

    if (fail == 0) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x0);
        unsigned char lock = intel_hdmi_common_i2c_read_extended(i2c, addr, 0x0C);
        SI5391B_DEBUG_PRINTF("SI5391B:  [0x000C] = 0x%02X\n", lock);
        while (lock != 0) {
            lock = intel_hdmi_common_i2c_read_extended(i2c, addr, 0x0C);
        }
        SI5391B_DEBUG_PRINTF("SI5391B:  locked after reconfiguration\n");
    } else {
        SI5391B_DEBUG_PRINTF("SI5391B:  failed reconfiguration\n");
    }
    return fail;
}

int set_si5391b_out_freq(intel_hdmi_common_i2c_instance_t *i2c, long freq, unsigned char out5_divider, unsigned char out6_divider)
{
    uint8_t addr = 0x76;

    SI5391B_DEBUG_PRINTF("SI5391B: Configure SI5391 OUT6 to frequency = %ldMhz\n", freq);
    SI5391B_DEBUG_PRINTF("SI5391B: Preamble\n");
    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page B\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0xB);
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x24, 0xC0);
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x25, 0x00);
    usleep(300000);

    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page 1: Configure OUT 5 and OUT6 dividers\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x1);
    if (out5_divider == 0) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x06);
    } else {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x02);
    }

    if (out6_divider == 0) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x26, 0x06);
    } else {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x26, 0x02);
    }

    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page 2: R5_REG and R6_REG\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x2);

    if (out5_divider == 0) {
      intel_hdmi_common_i2c_write_extended(i2c, addr  , 0x59, 0x00); 
    } else {
      unsigned char divider5_minus_1 = out5_divider - 1;
      intel_hdmi_common_i2c_write_extended(i2c, addr  , 0x59, divider5_minus_1);    
    }
   

    if (out6_divider == 0) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x5C, 0x00); 
    } else {
        unsigned char divider6_minus_1 = out6_divider - 1;
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x5C, divider6_minus_1);    
    }

    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page 3: N1_NUM, N1_DEN\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x3);

    if (freq == 594000000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0xD0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x07);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 297000000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0xA0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x0F);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 222750000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0xA0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x0F);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x84);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 185625000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x19);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 148500000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x40);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x1F);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x00);
    } else if (freq == 111375000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x40);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x1F);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x84);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 92812500) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x32);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 74250000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x80);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x3E);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 46406250) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x3);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x7F);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x5D);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x77);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x50);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x4D);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0xA8);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x8C);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90); 
    } else if (freq == 37125000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x7D);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 27843750) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x7D);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x84);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 27000000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x03);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x7D);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x80);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x00);        
    } else if (freq == 23203125) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xC8);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 18562500) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xFA);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 13921875) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xFA);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x84);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 11601562) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x74);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x71);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0xDD);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x41);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x01);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0xE0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x9E);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x8D);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 9281250) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xF4);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x01);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xB0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 6750000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xF4);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x01);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x80);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 5062500) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xE8);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x03);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0xC0);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
        } else if (freq == 4218750) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0x20);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x03);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x80);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else if (freq == 3375000) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0D, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0E, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x0F, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x10, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x11, 0xE8);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x12, 0x03);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x13, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x14, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x15, 0x00);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x16, 0x80);
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x21, 0x90);
    } else {
        SI5391B_DEBUG_PRINTF("SI5391B: Unexpected clock frequency requested\n");
        return 2;
    }

    SI5391B_DEBUG_PRINTF("SI5391B: Write to N1_UPDATE\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x17, 0x1);
    SI5391B_DEBUG_PRINTF("SI5391B: Write to N_UPDATE_ALL\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x38, 0x2);

    SI5391B_DEBUG_PRINTF("SI5391B: Post-amble\n");
    SI5391B_DEBUG_PRINTF("SI5391B: Write to Page B\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0xB);
    SI5391B_DEBUG_PRINTF("SI5391B: Write to 0x0B24 to 0xC3\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x24, 0xC3);
    SI5391B_DEBUG_PRINTF("SI5391B: Write to 0x0B25 to 0xC2\n");
    intel_hdmi_common_i2c_write_extended(i2c, addr, 0x25, 0x02);


    int fail = 0;
    unsigned int status = i2c_read_reg(i2c, 0x4);
    i2c_write_reg(i2c, 0x4, 0x1C);
    status = status & 0x1F; 
    if ((status > 3) || ((status & 0x1) == 0)) {
        SI5391B_DEBUG_PRINTF("SI5391B: failed, exiting\n\n");
        fail = 1;
    } else {
        SI5391B_DEBUG_PRINTF("SI5391B: success\n");
    }

    if (fail == 0) {
        intel_hdmi_common_i2c_write_extended(i2c, addr, 0x01, 0x0);
        unsigned char lock = intel_hdmi_common_i2c_read_extended(i2c, addr, 0x0C);
        SI5391B_DEBUG_PRINTF("SI5391B:  [0x000C] = 0x%02X\n", lock);
        while (lock != 0) {
            lock = intel_hdmi_common_i2c_read_extended(i2c, addr, 0x0C);
        }
        SI5391B_DEBUG_PRINTF("SI5391B:  locked after reconfiguration\n");
    } else {
        SI5391B_DEBUG_PRINTF("SI5391B:  failed reconfiguration\n");
    }
    return fail;

}