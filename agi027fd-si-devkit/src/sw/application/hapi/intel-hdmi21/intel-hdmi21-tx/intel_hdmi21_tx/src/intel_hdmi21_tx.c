/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <sys/time.h>
#include <time.h>
#include <stdint.h>
#include <stdio.h>

#include "intel_hdmi21_tx_regs.h"
#include "intel_hdmi21_tx_edid.h"
#include "intel_hdmi21_tx_io.h"
#include "intel_hdmi21_tx.h"

#define INTEL_HDMI_COMMON_SCDC_I2C_ADDR (0xA8)

// SCDC Update bits
#define FRL_START_BIT                   (1<<4)
#define FLT_UPDATE_BIT                  (1<<5)
#define FLT_RSED_UPDATE_BIT             (1<<6)

// SCDC Status bits
#define FLT_READY_BITMASK               (1<<6)

// SCDC source_test_config flags
#define FLT_NO_TIMEOUT_BITMASK          (1<<5)

#define INTEL_HDMI_SCDC_CONFIG_1_FRL_RATE_MSK  (0xF)
#define INTEL_HDMI_SCDC_CONFIG_1_FRL_RATE_OFST (0)
#define INTEL_HDMI_SCDC_CONFIG_1_FFE_LVL_MSK   (0xF)
#define INTEL_HDMI_SCDC_CONFIG_1_FFE_LVL_OFST  (4)

#ifndef ENABLE_LTS3_TIMER
#define ENABLE_LTS3_TIMER 1
#endif


///////////////////////////////////////
// STATIC FUNCTIONS
///////////////////////////////////////
static void link_training_state_1 (intel_hdmi21_tx_instance_t* instance);
static void enter_link_training_state_2(intel_hdmi21_tx_instance_t* instance);
static void link_training_state_2 (intel_hdmi21_tx_instance_t* instance);
static void enter_link_training_state_3 (intel_hdmi21_tx_instance_t* instance);
static void link_training_state_3 (intel_hdmi21_tx_instance_t* instance);
static void enter_link_training_state_4 (intel_hdmi21_tx_instance_t* instance);
static void enter_link_training_state_P (intel_hdmi21_tx_instance_t* instance);
static void link_training_state_P (intel_hdmi21_tx_instance_t* instance);
static void enter_link_training_state_L(intel_hdmi21_tx_instance_t* instance);
static void link_training_state_L(intel_hdmi21_tx_instance_t* instance);

static void hdmi_tx_reg_rmw(intel_hdmi21_tx_instance_t* instance, uint32_t address, uint32_t mask, uint32_t value)
{
    tx_write_reg(instance, address, (tx_read_reg(instance, address) & ~mask ) | (value & mask));
}

// FRL functions for link training 
static void wr_hdmi_tx_scdc_frl_start(intel_hdmi21_tx_instance_t* instance, int32_t scdc_frl_start)
{
    instance->frl_start = scdc_frl_start;
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_SCDC_FRL_CONTROL,
                             INTEL_HDMI_TX_SCDC_FRL_CONTROL_START_BIT,
                             (scdc_frl_start ? INTEL_HDMI_TX_SCDC_FRL_CONTROL_START_BIT : 0));
}

static void wr_hdmi_tx_scdc_frl_rate(intel_hdmi21_tx_instance_t* instance, uint32_t scdc_frl_rate)
{
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_SCDC_FRL_CONTROL,
                             INTEL_HDMI_TX_SCDC_FRL_CONTROL_RATE_MASK << INTEL_HDMI_TX_SCDC_FRL_CONTROL_RATE_OFST,
                             (scdc_frl_rate & INTEL_HDMI_TX_SCDC_FRL_CONTROL_RATE_MASK) << INTEL_HDMI_TX_SCDC_FRL_CONTROL_RATE_OFST);
}

static void wr_hdmi_tx_scdc_frl_pattern(intel_hdmi21_tx_instance_t* instance, uint32_t scdc_frl_pattern)
{
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_SCDC_FRL_CONTROL,
                             INTEL_HDMI_TX_SCDC_FRL_CONTROL_PATTERN_MASK << INTEL_HDMI_TX_SCDC_FRL_CONTROL_PATTERN_OFST,
                             (scdc_frl_pattern & INTEL_HDMI_TX_SCDC_FRL_CONTROL_PATTERN_MASK) << INTEL_HDMI_TX_SCDC_FRL_CONTROL_PATTERN_OFST);
}

static void hdmi_tx_irq_enable(intel_hdmi21_tx_instance_t* instance, uint32_t enable_bits)
{
    tx_write_reg(instance, INTEL_HDMI_TX_IRQ_MASK, (tx_read_reg( instance, (INTEL_HDMI_TX_IRQ_MASK) | enable_bits)));
}

static uint8_t hdmi_tx_scdc_read(intel_hdmi21_tx_instance_t* instance, uint8_t reg)
{
    return intel_hdmi_common_i2c_read_extended(&(instance->i2c_instance), INTEL_HDMI_COMMON_SCDC_I2C_ADDR >> 1, reg);
}

static void hdmi_tx_scdc_write(intel_hdmi21_tx_instance_t* instance, uint8_t reg, uint8_t value)
{
    intel_hdmi_common_i2c_write_extended(&(instance->i2c_instance), INTEL_HDMI_COMMON_SCDC_I2C_ADDR >> 1, reg, value);
}

static void start_2ms_timer(intel_hdmi21_tx_instance_t* instance)
{
    /* Enable the timeout checks*/
    instance->enable_2ms_timeout = true;
    instance->status_2ms_timeout = false;

    clock_gettime(CLOCK_MONOTONIC_RAW, &(instance->value_2ms_timeout));
}

static void start_link_training_timer(intel_hdmi21_tx_instance_t* instance)
{
    /* Enable the timeout checks*/
    instance->enable_link_training_timeout = true;
    instance->status_link_training_timeout = false;

    clock_gettime(CLOCK_MONOTONIC_RAW, &(instance->value_link_training_timeout));
}

static void check_timers(intel_hdmi21_tx_instance_t* instance)
{
    if (instance->enable_2ms_timeout || instance->enable_link_training_timeout)
    {
        struct timespec now;
        uint64_t delta_us;

        clock_gettime(CLOCK_MONOTONIC_RAW, &now);

        if (instance->enable_2ms_timeout)
        {
            delta_us = (now.tv_sec - instance->value_2ms_timeout.tv_sec) * 1000000 + 
                    (now.tv_nsec - instance->value_2ms_timeout.tv_nsec) / 1000;

            if (delta_us >= ALARM_TICK_2ms) {
                instance->status_2ms_timeout = true;

                clock_gettime(CLOCK_MONOTONIC_RAW, &(instance->value_2ms_timeout));
            }

        }

        if (instance->enable_link_training_timeout)
        {
            delta_us = (now.tv_sec - instance->value_link_training_timeout.tv_sec) * 1000000 + 
                    (now.tv_nsec - instance->value_link_training_timeout.tv_nsec) / 1000;
            
            if (delta_us >= ALARM_TICK_200ms) {
                instance->status_link_training_timeout = true;

                clock_gettime(CLOCK_MONOTONIC_RAW, &(instance->value_link_training_timeout));
            }

        }
    }
}


static void stop_2ms_timer(intel_hdmi21_tx_instance_t* instance)
{
    instance->enable_2ms_timeout = false;
    instance->status_2ms_timeout = false;
}


static void stop_link_training_timer(intel_hdmi21_tx_instance_t* instance)
{
    /* Disable the timeout checks*/
    instance->enable_link_training_timeout = false;
    instance->status_link_training_timeout = false;
}

int intel_hdmi21_tx_init (intel_hdmi21_tx_instance_t* instance, intel_hdmi21_tx_base_t base, intel_hdmi21_tx_phy_instance_t* phy_instance)
{
    int rv = 0; 

   	if(instance == NULL)
		return intel_hdmi_invalid_instance;
    if(phy_instance == NULL)
		return intel_hdmi_invalid_arguments;

	instance->base = base;
    instance->phy = phy_instance;
    instance->max_frl_rate = HDMI_TX_MAX_FRL_RATE;
    instance->sink_supports_frl = false;
    instance->scdc_sink_version = 0;
    instance->frl_start = 0;

intel_hdmi21_tx_cvo_init(&instance->cvo, base);

    rv = intel_hdmi_common_i2c_init(&(instance->i2c_instance), (intel_hdmi_common_i2c_base_t)(base), 100000000);
        if (rv != intel_hdmi_success)
    {
        HDMI21TX_DEBUG_PRINTF("intel_hdmi_common_i2c_init FAILED\n");
    }

    instance->link_training_state = link_training_init;

    // Initialise timers to safe states
    start_2ms_timer(instance);
    stop_2ms_timer(instance);
    start_link_training_timer(instance);
    stop_link_training_timer(instance);

    // reset FRL
    wr_hdmi_tx_scdc_frl_start(instance, 0x0);
    rv = intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);

    // Initialize Tx HPD ISR
    hdmi_tx_irq_enable(instance, INTEL_HDMI_TX_IRQ_HOTPLUG_DET_BIT);

    //reset TMDS ratio
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_STATUS, INTEL_HDMI_TX_STATUS_TMDS_RATIO_BIT, 0);

    return intel_hdmi_success;
}

void pause_msec (int32_t msec)
{
    long    delay_duration;
    clock_t current_time;
    clock_t start_time;

    delay_duration = msec*(CLOCKS_PER_SEC/1000);
    current_time = clock();
    start_time = clock();
    while( (current_time-start_time) < delay_duration )
        current_time = clock();
}

static void set_frl_rate (intel_hdmi21_tx_instance_t* instance, uint32_t rate, uint32_t ffe_level)
{
    uint8_t config1 = ((rate & INTEL_HDMI_SCDC_CONFIG_1_FRL_RATE_MSK) << INTEL_HDMI_SCDC_CONFIG_1_FRL_RATE_OFST) |
                      ((ffe_level & INTEL_HDMI_SCDC_CONFIG_1_FFE_LVL_MSK) << INTEL_HDMI_SCDC_CONFIG_1_FFE_LVL_OFST);

    wr_hdmi_tx_scdc_frl_start(instance, 0x0);

     // SCDC_CONFIG_1 => frl_rate and TxFFE levels
    hdmi_tx_scdc_write(instance, INTEL_HDMI_COMMON_SCDC_CONFIG_1, config1);
    pause_msec(10);
    (uint32_t)hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_CONFIG_1);
}

// this is a private function to the tx module called by intel_hdmi21_tx_edid_get_sink_support
void intel_hdmi21_tx_update_sink_version(intel_hdmi21_tx_instance_t* instance,intel_hdmi_sink_format_support_t* sink_format_support)
{
    if (sink_format_support->scdc_present == 1)
    {
        // Update source version in sink scdc (HDMI2.1 spec section 10.4.1.2) 
        instance->scdc_sink_version = hdmi_tx_scdc_read(instance,INTEL_HDMI_COMMON_SCDC_SINK_VER);
        hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_SOURCE_VER,1);
    }
    // HDMI TX now has all the information it needs to enter LTS1
    instance->sink_supports_frl = (sink_format_support->scdc_present && (sink_format_support->max_frl_rate > 0));
    instance->frl_rate = instance->max_frl_rate;
}

void link_training_state_1 (intel_hdmi21_tx_instance_t* instance)
{
    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);

    // check if sink can support FRL (sink_supports_frl / scdc_sink_version)
    // and FRL is requested for TX (frl_rate)
    if (instance->sink_supports_frl && instance->scdc_sink_version != 0 
        && instance->frl_rate > 0)
    {
        enter_link_training_state_2(instance);
    } 
    else
    {
        enter_link_training_state_L(instance);
    }
}

void enter_link_training_state_2(intel_hdmi21_tx_instance_t* instance)
{
    wr_hdmi_tx_scdc_frl_pattern(instance, 0x2222);
    wr_hdmi_tx_scdc_frl_start(instance, 0x0);

    // Clear FLT_Update in SCDC Update Flags Register
    hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_UPDATE_0, FLT_UPDATE_BIT);

    // Update FRL rate and reset PHY PLL
    wr_hdmi_tx_scdc_frl_rate(instance,instance->frl_rate);
    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);
    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,1);

    // Wait for PHY ready.  This will be checked in link_training_state_2
    instance->wait_phy_ready = true;
   	instance->link_training_state = link_training_LTS2;
}

void link_training_state_2 (intel_hdmi21_tx_instance_t* instance)
{

    if(instance->wait_phy_ready)
    {
        if(intel_hdmi21_tx_phy_ready(instance->phy))
        {
            instance->wait_phy_ready = false;
            instance->source_test_config = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_TEST_CONFIG);
        }
    }

    if(!instance->wait_phy_ready)
    {
        uint32_t flt_ready = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_STATUS_FLAG_0) & FLT_READY_BITMASK;
        if(flt_ready)
        {
            // Clear FLT update if set
            uint8_t update_flags = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_UPDATE_0);
            if(update_flags & FLT_UPDATE_BIT)
            {
                hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_UPDATE_0,FLT_UPDATE_BIT);
            }

            set_frl_rate (instance, 0, 0x0); //set to tmds first to reset frl register
            set_frl_rate (instance, instance->frl_rate, 0x0);
            enter_link_training_state_3(instance);
        }
    }

}

void enter_link_training_state_3 (intel_hdmi21_tx_instance_t* instance)
{
    if ( (instance->source_test_config & FLT_NO_TIMEOUT_BITMASK) != FLT_NO_TIMEOUT_BITMASK)
    {
        stop_link_training_timer(instance);
        start_link_training_timer(instance);
    }

    // Set timer for 2ms polling during LTS3
    // Note that this is a recurring alarm until explicitly stopped
    stop_2ms_timer(instance);
    start_2ms_timer(instance);
   	instance->link_training_state = link_training_LTS3;

}

void link_training_state_3 (intel_hdmi21_tx_instance_t* instance)
{
    if (instance->status_link_training_timeout == true)
    {
        stop_link_training_timer(instance);
        instance->frl_rate = 0;
        enter_link_training_state_L(instance);
    }
    else if(instance->status_2ms_timeout == true)
    {
        start_2ms_timer(instance);

        uint8_t update_flags = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_UPDATE_0);

        // Check FRL start bit is clear to indicate that sink has started link training
        if((update_flags & FRL_START_BIT) == 0)
        {
            if((update_flags & FLT_UPDATE_BIT) == FLT_UPDATE_BIT)
            {
                uint16_t ltp_req;

                stop_2ms_timer(instance);

                

                ltp_req = ((uint16_t)hdmi_tx_scdc_read(instance,INTEL_HDMI_COMMON_SCDC_STATUS_FLAG_2) << 8) | 
                                     hdmi_tx_scdc_read(instance,INTEL_HDMI_COMMON_SCDC_STATUS_FLAG_1);

                // Clear FLT update
                hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_UPDATE_0,FLT_UPDATE_BIT);

                //VERBOSE_PRINTF("FRL LTP REQ: CH3/CH2/CH1/CH0 = 0x%04x\n",ltp_req);

                // Note: FRL Rates 1 and 2 use only lanes 0-2
                if(ltp_req == 0x0000 || (instance->frl_rate < 3 && (ltp_req & 0xFFF) == 0x000))
                {
                    // LTP_Req zero for all active lanes ->  Link training finished
                    wr_hdmi_tx_scdc_frl_pattern(instance, 0); // clear link training pattern
                    stop_link_training_timer(instance);
                    enter_link_training_state_P(instance);
                }
                else if(ltp_req == 0xFFFF || (instance->frl_rate < 3 && (ltp_req & 0xFFF) == 0xFFF))
                {
                    // LTP_Req 0xF for all active lanes -> Test at Lower Rate
                    enter_link_training_state_4 (instance);
                }
                // update ltp if all active lanes are training pattern 1-8 (0 is excluded above)
                else if((ltp_req & 0x000f) <= 0x0008 &&
                        (ltp_req & 0x00f0) <= 0x0080 &&
                        (ltp_req & 0x0f00) <= 0x0800 &&
                        (instance->frl_rate < 3 || (ltp_req & 0xf000) <= 0x8000))
                {
                    // set new pattern and restart polling
                    wr_hdmi_tx_scdc_frl_pattern(instance, ltp_req);
                    start_2ms_timer(instance);
                }
            }
        }
    }
}

void enter_link_training_state_4 (intel_hdmi21_tx_instance_t* instance)
{
    // Link train at lower rate
    if(instance->frl_rate > 0)
    {
        instance->frl_rate--;
    }

    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);
    if (instance->frl_rate == 0)
    {
        // Drop back to TMDS mode
        enter_link_training_state_L(instance);
    }
    else
    {
        // Update FRL rate and reset PHY PLL
        wr_hdmi_tx_scdc_frl_rate(instance,instance->frl_rate);
        intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);
        intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,1);

        // Wait for PHY ready.  This will be checked in link_training_state_4
        instance->wait_phy_ready = true;
       	instance->link_training_state = link_training_LTS4;
    }

}

void link_training_state_4(intel_hdmi21_tx_instance_t* instance)
{
    if(instance->wait_phy_ready)
    {
        if(intel_hdmi21_tx_phy_ready(instance->phy))
        {
            instance->wait_phy_ready = false;
    
            set_frl_rate(instance, instance->frl_rate, 0x0);
            uint8_t update_flags = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_UPDATE_0);

            // Clear FLT_update in scdc by writing 1 to it        
            if (update_flags & FLT_UPDATE_BIT)
            {
                hdmi_tx_scdc_write(instance, INTEL_HDMI_COMMON_SCDC_UPDATE_0, FLT_UPDATE_BIT);
            }
            enter_link_training_state_3(instance);
        }
    }

}

void enter_link_training_state_P(intel_hdmi21_tx_instance_t* instance)
{
    stop_2ms_timer(instance);
    start_2ms_timer(instance);
   	instance->link_training_state = link_training_LTSP;
}

void link_training_state_P (intel_hdmi21_tx_instance_t* instance)
{
    if (instance->status_2ms_timeout)
    {
        uint8_t update_flags = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_UPDATE_0);
        if (update_flags == 0xFF)
        {
            // bad i2c read 
            stop_2ms_timer(instance);
            return;
        }
        // Timer needs refreshed to know when to poll again.
        start_2ms_timer(instance);

        if((update_flags & FRL_START_BIT) == FRL_START_BIT)
        {
            // frl_start is asserted. Source sends normal video
            wr_hdmi_tx_scdc_frl_start(instance, 0x1);
            hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_UPDATE_0, FRL_START_BIT);

        }
        else if ((update_flags & FLT_UPDATE_BIT) == FLT_UPDATE_BIT)
        {
            // Source stops FRL transmission
            stop_2ms_timer(instance);

            wr_hdmi_tx_scdc_frl_pattern(instance, 0x2222);
            wr_hdmi_tx_scdc_frl_start(instance, 0x0);
            hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_UPDATE_0, FLT_UPDATE_BIT);
            enter_link_training_state_3(instance);

        }
    }
}

void enter_link_training_state_L (intel_hdmi21_tx_instance_t* instance)
{
    set_frl_rate (instance, 0, 0x0);
    
    // If flt_update bit set then clear it by writing 1 to it
    uint8_t update_flags = hdmi_tx_scdc_read(instance, INTEL_HDMI_COMMON_SCDC_UPDATE_0);
    if (update_flags & FLT_UPDATE_BIT)
    {
        hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_UPDATE_0,FLT_UPDATE_BIT);
    }

    instance->frl_rate = 0;
    // Update FRL rate and reset PHY PLL
    wr_hdmi_tx_scdc_frl_rate(instance,instance->frl_rate);
    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);
    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,1);

    // Wait for PHY ready.  This will be checked in link_training_state_L
    instance->wait_phy_ready = true;
	instance->link_training_state = link_training_LTSL;

}

void link_training_state_L (intel_hdmi21_tx_instance_t* instance)
{
    if(instance->wait_phy_ready)
    {
        if(intel_hdmi21_tx_phy_ready(instance->phy))
        {
            instance->wait_phy_ready = false;
        }
    }
}

void intel_hdmi21_tx_set_frl_rate(intel_hdmi21_tx_instance_t* instance, uint32_t rate)
{
    instance->frl_rate = rate;
    wr_hdmi_tx_scdc_frl_rate(instance, instance->frl_rate);
}

uint32_t intel_hdmi21_tx_get_frl_rate(intel_hdmi21_tx_instance_t* instance)
{
    if (instance == NULL)
        return -1;

    return instance->frl_rate;
}

uint32_t intel_hdmi21_tx_get_frl_start(intel_hdmi21_tx_instance_t* instance)
{
    if (instance == NULL)
        return -1;

    return instance->frl_start;
}

int intel_hdmi21_tx_reconfig (intel_hdmi21_tx_instance_t* instance, uint32_t rate)
{
   	if (instance == NULL)
		return intel_hdmi_invalid_instance;

	if (instance->link_training_state == link_training_LTSP)
    {
        stop_2ms_timer(instance);
        instance->source_test_config = 0x00;
        //instance->value_link_training_timeout = 0;

        wr_hdmi_tx_scdc_frl_pattern(instance, 0x2222);
        wr_hdmi_tx_scdc_frl_start(instance, 0x0);
        intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);
    }

    instance->frl_rate = rate;
	
	//To avoid re-trigger link training before the previous link training completed
	if (instance->link_training_state == link_training_init ||
        instance->link_training_state == link_training_LTSP ||
        instance->link_training_state == link_training_LTSL)
    {
	    link_training_state_1(instance);
       	return intel_hdmi_success;    
	}
	return intel_hdmi_unknown;    
}

intel_hdmi21_tx_link_training_state_t intel_hdmi21_tx_poll(intel_hdmi21_tx_instance_t* instance)
{
   	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    intel_hdmi21_tx_link_training_state_t last_state;
    do
    {
        check_timers(instance);

        // this may loop through more than one state depending on state transitions
        last_state = instance->link_training_state;
        switch(instance->link_training_state)
        {
            case link_training_init:
               //enter_link_training_state_1(instance);
                break;
            case link_training_LTS1:
                //printf("link_training_state_1\n");
                link_training_state_1(instance);
                break;
            case link_training_LTS2:
                //printf("link_training_state_2\n");
                link_training_state_2(instance);
                break;
            case link_training_LTS3:
                //printf("link_training_state_3\n");
                link_training_state_3(instance);
                break;
            case link_training_LTS4:
                //printf("link_training_state_4\n");
                link_training_state_4(instance);
                break;
            case link_training_LTSL:
                //printf("link_training_state_L\n");
                link_training_state_L(instance);
                break;
            case link_training_LTSP:
                //printf("link_training_state_P\n");
                link_training_state_P(instance);
                break;
            default:
                break;
        }
    }
    while(instance->link_training_state != last_state);

    return instance->link_training_state;
}

int intel_hdmi21_tx_stop_transmit(intel_hdmi21_tx_instance_t* instance)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    if (instance->frl_rate > 0)
    {
        stop_2ms_timer(instance);
        instance->source_test_config = 0x00;
        instance->enable_2ms_timeout = 0;
        //instance->value_link_training_timeout = 0;
    }
    wr_hdmi_tx_scdc_frl_pattern(instance, 0x2222);
    wr_hdmi_tx_scdc_frl_start(instance, 0x0);
    intel_hdmi21_tx_phy_xcvr_pll_reset(instance->phy,0);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_enable(intel_hdmi21_tx_instance_t* instance, uint32_t enable)
{    
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_STATUS, INTEL_HDMI_TX_STATUS_TX_ENABLE_BIT, enable ? INTEL_HDMI_TX_STATUS_TX_ENABLE_BIT : 0);
	
    return intel_hdmi_success;    
}

int intel_hdmi21_tx_set_interlaced_mode(intel_hdmi21_tx_instance_t* instance, uint32_t interlaced)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_STATUS, INTEL_HDMI_TX_STATUS_INTERLACED_BIT, interlaced ? INTEL_HDMI_TX_STATUS_INTERLACED_BIT : 0);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_set_dvi_mode(intel_hdmi21_tx_instance_t* instance, uint8_t enable)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_STATUS, INTEL_HDMI_TX_STATUS_DVI_MODE_BIT, enable ? 0 : INTEL_HDMI_TX_STATUS_DVI_MODE_BIT);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_avmute_set(intel_hdmi21_tx_instance_t* instance, int32_t avmute_set)
{
   	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_STATUS, INTEL_HDMI_TX_STATUS_AV_MUTE_SET_BIT, avmute_set ? INTEL_HDMI_TX_STATUS_AV_MUTE_SET_BIT : 0);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_avmute_clear(intel_hdmi21_tx_instance_t* instance, int32_t avmute_clear)
{
   	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_STATUS, INTEL_HDMI_TX_STATUS_AV_MUTE_CLR_BIT, avmute_clear ? INTEL_HDMI_TX_STATUS_AV_MUTE_CLR_BIT : 0);

	return intel_hdmi_success;    
}

uint8_t intel_hdmi21_tx_get_hotplug_detect(intel_hdmi21_tx_instance_t* instance)
{
    uint8_t value  =  0 ;
	if (instance == NULL)
		return value;
    value = (uint8_t)((tx_read_reg(instance, INTEL_HDMI_TX_STATUS) & INTEL_HDMI_TX_STATUS_HOTPLUG_DET_BIT) ? 1 : 0);
	return value;
    
}

int intel_hdmi21_tx_set_timings(intel_hdmi21_tx_instance_t* instance, const intel_hdmi_timings_t* timings, intel_hdmi_color_space_t color_space)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

	if (timings == NULL)
		return intel_hdmi_invalid_arguments;

	uint32_t h_active = timings->h_active / (color_space == intel_hdmi_color_space_yuv420 ? 2 : 1);
	uint32_t h_front = timings->h_front / (color_space == intel_hdmi_color_space_yuv420 ? 2 : 1);
	uint32_t h_sync = timings->h_sync / (color_space == intel_hdmi_color_space_yuv420 ? 2 : 1);
	uint32_t h_back = timings->h_back / (color_space == intel_hdmi_color_space_yuv420 ? 2 : 1);

	uint32_t reg_video_active = ((h_active & INTEL_HDMI_TX_VIDEO_ACTIVE_HOR_MSK) << INTEL_HDMI_TX_VIDEO_ACTIVE_HOR_OFST) | 
                                ((timings->v_active & INTEL_HDMI_TX_VIDEO_ACTIVE_VER_MSK) << INTEL_HDMI_TX_VIDEO_ACTIVE_VER_OFST);
	uint32_t reg_video_front = ((h_front & INTEL_HDMI_TX_VIDEO_HOR_FRONT_MSK) << INTEL_HDMI_TX_VIDEO_HOR_FRONT_OFST) | 
                               ((timings->v_front_a & INTEL_HDMI_TX_VIDEO_VER_FRONT_A_MSK) << INTEL_HDMI_TX_VIDEO_VER_FRONT_A_OFST) |
                               ((timings->v_front_b & INTEL_HDMI_TX_VIDEO_VER_FRONT_B_MSK) << INTEL_HDMI_TX_VIDEO_VER_FRONT_B_OFST);
	uint32_t reg_video_sync = ((h_sync & INTEL_HDMI_TX_VIDEO_H_SYNC_MSK) << INTEL_HDMI_TX_VIDEO_H_SYNC_OFST) |
                              ((timings->h_polarity & INTEL_HDMI_TX_VIDEO_H_SYNC_POL_MSK) << INTEL_HDMI_TX_VIDEO_H_SYNC_POL_OFST) |
                              ((timings->v_sync_a & INTEL_HDMI_TX_VIDEO_V_SYNC_A_MSK) << INTEL_HDMI_TX_VIDEO_V_SYNC_A_OFST) |
                              ((timings->v_sync_b & INTEL_HDMI_TX_VIDEO_V_SYNC_B_MSK) << INTEL_HDMI_TX_VIDEO_V_SYNC_B_OFST) |
                              ((timings->v_polarity & INTEL_HDMI_TX_VIDEO_V_SYNC_POL_MSK) << INTEL_HDMI_TX_VIDEO_V_SYNC_POL_OFST);
	uint32_t reg_video_back = ((h_back & INTEL_HDMI_TX_VIDEO_HOR_BACK_MSK) << INTEL_HDMI_TX_VIDEO_HOR_BACK_OFST) |
                              ((timings->v_back_a & INTEL_HDMI_TX_VIDEO_VER_BACK_A_MSK) << INTEL_HDMI_TX_VIDEO_VER_BACK_A_OFST) |
                              ((timings->v_back_b & INTEL_HDMI_TX_VIDEO_VER_BACK_B_MSK) << INTEL_HDMI_TX_VIDEO_VER_BACK_B_OFST);

    tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_ACTIVE,reg_video_active);
    tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_FRONT,reg_video_front);
    tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_SYNC,reg_video_sync);
    tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_BACK,reg_video_back);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_set_color_space(intel_hdmi21_tx_instance_t* instance, intel_hdmi_color_space_t color_space)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (color_space != intel_hdmi_color_space_rgb444 &&
        color_space != intel_hdmi_color_space_yuv422 &&
        color_space != intel_hdmi_color_space_yuv444 &&
        color_space != intel_hdmi_color_space_yuv420)
        return intel_hdmi_invalid_arguments;

    uint32_t video_format = tx_read_reg(instance, INTEL_HDMI_TX_VIDEO_FORMAT) & ~(INTEL_HDMI_TX_COLOR_ENCODING_MSK << INTEL_HDMI_TX_COLOR_ENCODING_OFST);
    video_format |= (uint32_t)intel_hdmi_color_space_rgb444 << INTEL_HDMI_TX_COLOR_ENCODING_OFST;
  	tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_FORMAT,video_format);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_set_color_depth(intel_hdmi21_tx_instance_t* instance, intel_hdmi_color_depth_t color_depth)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    uint32_t video_format = tx_read_reg(instance, INTEL_HDMI_TX_VIDEO_FORMAT) & ~(INTEL_HDMI_TX_COLOR_DEPTH_MSK << INTEL_HDMI_TX_COLOR_DEPTH_OFST);

    if (color_depth == intel_hdmi_color_depth_bpc_8)
        video_format |= (0x4 << INTEL_HDMI_TX_COLOR_DEPTH_OFST);
    else if(color_depth == intel_hdmi_color_depth_bpc_10)
        video_format |= (0x5 << INTEL_HDMI_TX_COLOR_DEPTH_OFST);
    else if(color_depth == intel_hdmi_color_depth_bpc_12)
        video_format |= (0x6 << INTEL_HDMI_TX_COLOR_DEPTH_OFST);
    else if(color_depth == intel_hdmi_color_depth_bpc_16)
        video_format |= (0x7 << INTEL_HDMI_TX_COLOR_DEPTH_OFST);
    else
        return intel_hdmi_invalid_arguments;

    // Read the format
	tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_FORMAT,video_format);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_set_oversampling(intel_hdmi21_tx_instance_t* instance, uint32_t oversample)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (oversample > 3)
        return intel_hdmi_invalid_arguments;

    uint32_t video_format = tx_read_reg(instance, INTEL_HDMI_TX_VIDEO_FORMAT) & ~(INTEL_HDMI_TX_OVERSAMPLE_MSK << INTEL_HDMI_TX_OVERSAMPLE_OFST);
    video_format |= (oversample << INTEL_HDMI_TX_OVERSAMPLE_OFST);
	tx_write_reg(instance, INTEL_HDMI_TX_VIDEO_FORMAT,video_format);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_enable_avi_infoframe(intel_hdmi21_tx_instance_t* instance, int32_t enable)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    // Note 0 to enable, 1 to stop transmission
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_AVI_CONTROL, INTEL_HDMI_TX_AVI_CONTROL_ACTIVE_N_BIT, enable ? 0 : INTEL_HDMI_TX_AVI_CONTROL_ACTIVE_N_BIT);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_avi_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* avi)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (avi == NULL)
        return intel_hdmi_invalid_arguments;

    uint32_t avi_pb_0_3 = ((avi[0] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB0_OFST) |
                          ((avi[1] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB1_OFST) |
                          ((avi[2] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB2_OFST) |
                          ((avi[3] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB3_OFST);
    uint32_t avi_pb_4_7 = ((avi[4] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB4_OFST) |
                          ((avi[5] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB5_OFST) |
                          ((avi[6] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB6_OFST) |
                          ((avi[7] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB7_OFST);
    uint32_t avi_pb_8_11 =  ((avi[8] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB8_OFST) |
                            ((avi[9] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB9_OFST) |
                            ((avi[10] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB10_OFST) |
                            ((avi[11] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB11_OFST);
    uint32_t avi_pb_12_14 = ((avi[12] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB12_OFST) |
                            ((avi[13] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB13_OFST) |
                            ((avi[14] & 0xFF) << INTEL_HDMI_TX_AVI_PKT_PB14_OFST);
    
    tx_write_reg(instance, INTEL_HDMI_TX_AVI_PCKT_DATA0, avi_pb_0_3);
    tx_write_reg(instance, INTEL_HDMI_TX_AVI_PCKT_DATA1, avi_pb_4_7);
    tx_write_reg(instance, INTEL_HDMI_TX_AVI_PCKT_DATA2, avi_pb_8_11);
    tx_write_reg(instance, INTEL_HDMI_TX_AVI_PCKT_DATA3, avi_pb_12_14);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_enable_vs_infoframe(intel_hdmi21_tx_instance_t* instance, int32_t enable)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    // Note 0 to enable, 1 to stop transmission
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_VSI_CONTROL, INTEL_HDMI_TX_VSI_CONTROL_ACTIVE_N_BIT, enable ? 0 : INTEL_HDMI_TX_VSI_CONTROL_ACTIVE_N_BIT);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_vsi_packet_header(intel_hdmi21_tx_instance_t* instance, uint32_t length, uint32_t packet_version, uint32_t packet_type) 
{ 
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    uint32_t write_data = ((packet_type & INTEL_HDMI_TX_VSI_PCKT_TYPE_MSK) << INTEL_HDMI_TX_VSI_PCKT_TYPE_OFST) |
               ((packet_version & INTEL_HDMI_TX_VSI_PCKT_VERSION_MSK) << INTEL_HDMI_TX_VSI_PCKT_VERSION_OFST) |
               ((length & INTEL_HDMI_TX_VSI_PCKT_LENGTH_MSK) << INTEL_HDMI_TX_VSI_PCKT_LENGTH_OFST);
             
    tx_write_reg(instance, INTEL_HDMI_TX_VSI_PCKT_HEADER, write_data);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_vsi_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* vsi)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (vsi == NULL)
        return intel_hdmi_invalid_arguments;

    uint32_t vsi_pb_0_3 = ((vsi[0] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB0_OFST) |
                          ((vsi[1] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB1_OFST) |
                          ((vsi[2] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB2_OFST) |
                          ((vsi[3] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB3_OFST);
    uint32_t vsi_pb_4_6 = ((vsi[4] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB4_OFST)  | 
                          ((vsi[5] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB5_OFST) | 
                          ((vsi[6] & 0xFF) << INTEL_HDMI_TX_VSI_BUF_DATA_PB6_OFST);
    
    tx_write_reg(instance, INTEL_HDMI_TX_VSI_PCKT_DATA0, vsi_pb_0_3);
    tx_write_reg(instance, INTEL_HDMI_TX_VSI_PCKT_DATA1, vsi_pb_4_6);

	return intel_hdmi_success;    
}

int intel_hdmi21_tx_user_packet_ctrl(intel_hdmi21_tx_instance_t* instance, uint32_t number_of_slots, uint32_t packet_slot, uint32_t packet_mode) 
{ 
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    uint32_t write_data = ((packet_mode & INTEL_HDMI_TX_USR_PCKT_MODE_MSK) << INTEL_HDMI_TX_USR_PCKT_MODE_OFST) |
               ((packet_slot & INTEL_HDMI_TX_USR_PCKT_SLOT_MSK) << INTEL_HDMI_TX_USR_PCKT_SLOT_OFST) |
               ((number_of_slots & INTEL_HDMI_TX_USR_PCKT_NUMBER_MSK) << INTEL_HDMI_TX_USR_PCKT_NUMBER_OFST);
              
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_CONTROL, write_data);

	return intel_hdmi_success;
}

int intel_hdmi21_tx_user_packet_data(intel_hdmi21_tx_instance_t* instance, uint32_t* user_packet)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (user_packet == NULL)
        return intel_hdmi_invalid_arguments;
    
    uint32_t user_packet_hb_0_2 = ((user_packet[28] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_HB0_OFST) |
                                ((user_packet[29] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_HB1_OFST) |
                                ((user_packet[30] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_HB2_OFST);
    uint32_t user_packet_data_0_3 =   ((user_packet[0] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB0_OFST) |
                                    ((user_packet[1] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB1_OFST) |
                                    ((user_packet[2] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB2_OFST) |
                                    ((user_packet[3] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB3_OFST);
    uint32_t user_packet_data_4_6 =   ((user_packet[4] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB4_OFST) |
                                    ((user_packet[5] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB5_OFST) |
                                    ((user_packet[6] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB6_OFST);
    uint32_t user_packet_data_7_10 =  ((user_packet[7] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB7_OFST) |
                                    ((user_packet[8] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB8_OFST) |
                                    ((user_packet[9] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB9_OFST) |
                                    ((user_packet[10] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB10_OFST);
    uint32_t user_packet_data_11_13 = ((user_packet[11] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB11_OFST) |
                                    ((user_packet[12] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB12_OFST) |
                                    ((user_packet[13] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB13_OFST);
    uint32_t user_packet_data_14_17 = ((user_packet[14] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB14_OFST) |
                                    ((user_packet[15] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB15_OFST) |
                                    ((user_packet[16] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB16_OFST) | 
                                    ((user_packet[17] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB17_OFST);
    uint32_t user_packet_data_18_20 = ((user_packet[18] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB18_OFST) |
                                    ((user_packet[19] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB19_OFST) |
                                    ((user_packet[20] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB20_OFST);
    uint32_t user_packet_data_21_24 = ((user_packet[21] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB21_OFST) |
                                    ((user_packet[22] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB22_OFST) |
                                    ((user_packet[23] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB23_OFST) |
                                    ((user_packet[24] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB24_OFST);
    uint32_t user_packet_data_25_27 = ((user_packet[25] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB25_OFST) |
                                    ((user_packet[26] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB26_OFST) |
                                    ((user_packet[27] & 0xFF) << INTEL_HDMI_TX_USR_BUF_DATA_PB27_OFST);
    
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA0, user_packet_hb_0_2);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA1, user_packet_data_0_3);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA2, user_packet_data_4_6);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA3, user_packet_data_7_10);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA4, user_packet_data_11_13);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA5, user_packet_data_14_17);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA6, user_packet_data_18_20);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA7, user_packet_data_21_24);
    tx_write_reg(instance, INTEL_HDMI_TX_USR_PCKT_DATA8, user_packet_data_25_27);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_enable_audio_infoframe(intel_hdmi21_tx_instance_t* instance, int32_t enable)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    // Note 0 to enable, 1 to stop transmission
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_AI_PCKT_CONTROL, INTEL_HDMI_TX_AI_CONTROL_ACTIVE_N_BIT, enable ? 0 : INTEL_HDMI_TX_AI_CONTROL_ACTIVE_N_BIT);

	return intel_hdmi_success;
}

int intel_hdmi21_tx_ai_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* ai_data)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (ai_data == NULL)
        return intel_hdmi_invalid_arguments;

    tx_write_reg(instance, INTEL_HDMI_TX_AI_PCKT_DATA0, ai_data[0]);
    tx_write_reg(instance, INTEL_HDMI_TX_AI_PCKT_DATA1, ai_data[1]);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_enable_audio_metadata(intel_hdmi21_tx_instance_t* instance, int32_t enable)
{

	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    // Note 0 to enable, 1 to stop transmission
    hdmi_tx_reg_rmw(instance, INTEL_HDMI_TX_AM_PCKT_CONTROL, INTEL_HDMI_TX_AM_PKT_CTRL_ACTIVE_N_BIT, enable ? 0 : INTEL_HDMI_TX_AM_PKT_CTRL_ACTIVE_N_BIT);

	return intel_hdmi_success;
}

int	intel_hdmi21_tx_am_packet_data (intel_hdmi21_tx_instance_t* instance, uint32_t* am_packet)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;
    if (am_packet == NULL)
        return intel_hdmi_invalid_arguments;

    // Copy AM to register format masking 32 bits to 8 bit packet bytes
    // Note that number of bytes packed into each register varies
    uint32_t am_packet_hb_0_2 = ((am_packet[20] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_HB0_OFST) |
                              ((am_packet[21] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_HB1_OFST) |
                              ((am_packet[22] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_HB2_OFST);
    uint32_t am_packet_data_0_3 =     ((am_packet[0] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB0_OFST) | 
                                    ((am_packet[1] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB1_OFST) |
                                    ((am_packet[2] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB2_OFST) | 
                                    ((am_packet[3] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB3_OFST);
    uint32_t am_packet_data_4_6 =     ((am_packet[4] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB4_OFST) |
                                    ((am_packet[5] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB5_OFST) |
                                    ((am_packet[6] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB6_OFST);
    uint32_t am_packet_data_7_10 =    ((am_packet[7] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB7_OFST) |
                                    ((am_packet[8] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB8_OFST) |
                                    ((am_packet[9] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB9_OFST) | 
                                    ((am_packet[10] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB10_OFST);
    uint32_t am_packet_data_11_13 =   ((am_packet[11] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB11_OFST) |
                                    ((am_packet[12] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB12_OFST) |
                                    ((am_packet[13] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB13_OFST);
    uint32_t am_packet_data_14_17 =   ((am_packet[14] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB14_OFST) |
                                    ((am_packet[15] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB15_OFST) |
                                    ((am_packet[16] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB16_OFST) |
                                    ((am_packet[17] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB17_OFST);
    uint32_t am_packet_data_18_19 =   ((am_packet[18] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB18_OFST) |
                                    ((am_packet[19] & 0xFF) << INTEL_HDMI_TX_AM_PKT_DATA_PB19_OFST);
    
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA0, am_packet_hb_0_2);
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA1, am_packet_data_0_3);
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA2, am_packet_data_4_6);
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA3, am_packet_data_7_10);
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA4, am_packet_data_11_13);
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA5, am_packet_data_14_17);
    tx_write_reg(instance, INTEL_HDMI_TX_AM_PCKT_DATA6, am_packet_data_18_19);
    
	return intel_hdmi_success;
}

int intel_hdmi21_tx_set_tmds_config(intel_hdmi21_tx_instance_t* instance, uint8_t enable_scrambling, intel_hdmi_tmds_ratio_t tmds_ratio)
{
	if (instance == NULL)
		return intel_hdmi_invalid_instance;

    uint8_t scdc_tmds_cfg;
	uint32_t reg_status_ctrl = tx_read_reg(instance, INTEL_HDMI_TX_STATUS);
	reg_status_ctrl &= ~INTEL_HDMI_TX_STATUS_SCRAMBLER_ENABLE_BIT;
    reg_status_ctrl &= ~INTEL_HDMI_TX_STATUS_TMDS_RATIO_BIT;
	reg_status_ctrl |= (enable_scrambling ? INTEL_HDMI_TX_STATUS_SCRAMBLER_ENABLE_BIT : 0);
	reg_status_ctrl |= (tmds_ratio == intel_hdmi_tmds_ratio_one_over_40) ? INTEL_HDMI_TX_STATUS_TMDS_RATIO_BIT : 0;
	tx_write_reg(instance, INTEL_HDMI_TX_STATUS, reg_status_ctrl);

	// Write corresponding setting to sink via scdc
    scdc_tmds_cfg = hdmi_tx_scdc_read(instance,INTEL_HDMI_COMMON_SCDC_TMDS_CONFIG);
    scdc_tmds_cfg &= ~0x3;
    scdc_tmds_cfg |= (enable_scrambling ? 1 : 0) | (((tmds_ratio == intel_hdmi_tmds_ratio_one_over_40) ? 1 : 0) << 1);
    hdmi_tx_scdc_write(instance,INTEL_HDMI_COMMON_SCDC_TMDS_CONFIG, scdc_tmds_cfg);

	return intel_hdmi_success;
}

int intel_hdmi21_tx_set_output_mode(intel_hdmi21_tx_instance_t* instance, unsigned int bank_sel, const cvo_params_t* cvo_params,
                                unsigned int vid_std, unsigned int sof_sample, unsigned int sof_line, unsigned int vco_clk_div)
{
    return intel_hdmi21_tx_cvo_set_output_mode(&(instance->cvo), bank_sel, cvo_params, vid_std, sof_sample, sof_line, vco_clk_div);
}

