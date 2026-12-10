/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <stddef.h>

#include "intel_hdmi21_common_return_types.h"
#include "intel_hdmi21_common_i2c.h"
#include "intel_hdmi21_common_i2c_regs.h"

#include "stdio.h"

#define INTEL_HDMI_COMMON_I2C_WAIT_TIMEOUT_MAX_US (1000) // This will hang if no I2C present - needs a better implementation

int intel_hdmi_common_i2c_init(intel_hdmi_common_i2c_instance_t* instance, intel_hdmi_common_i2c_base_t base, uint32_t sys_clk)
{

	if(instance == NULL)
    {
         return intel_hdmi_invalid_instance;
    }
    if(sys_clk == 0)
	{
         return intel_hdmi_invalid_arguments;
    }
	instance->base = base;

	// Disable core (also puts it in 100kHz mode)
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_CTRL, 0);

	// Disabling all interrupts as we do not use them
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_ISER, 0);

	intel_hdmi_common_i2c_clear_isr(instance);

	// Setup scl count in terms of system clock cycles (split in half for high and low portions)
	// Assuming 100kHz on i2c
	uint32_t scl_count = (sys_clk + 99000)/100000;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_SCL_LOW, scl_count/2);
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_SCL_HIGH, (scl_count+1)/2);
	//set SDA hold to roughly half scl low time
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_SDA_HOLD, scl_count/4);
	// Enable core
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_CTRL, 1);

	return intel_hdmi_success;
}

void intel_hdmi_common_i2c_write_simple(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t data)
{
	if(instance == NULL)
		return;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write data
	tx_word = data | INTEL_HDMI_COMMON_I2C_STOP_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	intel_hdmi_common_i2c_wait_busy(instance);
}


uint8_t intel_hdmi_common_i2c_read_simple(intel_hdmi_common_i2c_instance_t* instance, uint8_t address)
{
	if(instance == NULL)
		return 0;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address for reading
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_READ_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// read data
	tx_word = INTEL_HDMI_COMMON_I2C_STOP_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	intel_hdmi_common_i2c_wait_busy(instance);
	int32_t ctr = 0;
	while((intel_hdmi_common_i2c_receive_data_fill(instance) == 0) && (ctr++ < INTEL_HDMI_COMMON_I2C_WAIT_TIMEOUT_MAX_US))
	{
		i2c_wait_us(1);
	}

	return i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_RX_DATA);
}


void intel_hdmi_common_i2c_write_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg, uint8_t data)
{
	if(instance == NULL)
		return;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write register address
	tx_word = reg;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write data
	tx_word = data | INTEL_HDMI_COMMON_I2C_STOP_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	intel_hdmi_common_i2c_wait_busy(instance);
}

uint8_t intel_hdmi_common_i2c_read_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg)
{
	if(instance == NULL)
		return 0;

	// workaround to clear fifo
	while(intel_hdmi_common_i2c_receive_data_fill(instance) != 0) {
	  i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_RX_DATA);
	}
    
	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write register address
	tx_word = reg;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write address for reading
	tx_word = address << 1;
	tx_word = tx_word | INTEL_HDMI_COMMON_I2C_READ_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// read data
	tx_word = INTEL_HDMI_COMMON_I2C_STOP_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	intel_hdmi_common_i2c_wait_busy(instance);
	int32_t  ctr = 0;
	while((intel_hdmi_common_i2c_receive_data_fill(instance) == 0) && (ctr++ < INTEL_HDMI_COMMON_I2C_WAIT_TIMEOUT_MAX_US))
	{
		i2c_wait_us(1);
	}


	return i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_RX_DATA);
}

void intel_hdmi_common_i2c_burst_read_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg, uint8_t burst_size, uint8_t* data)
{
	if(instance == NULL)
		return;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write register address
	tx_word = reg;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write address for reading
	tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_READ_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	for (int i=0; i<burst_size; i++)
	{
		// read data
		if (i==burst_size-1)
		{
			tx_word = INTEL_HDMI_COMMON_I2C_STOP_FLAG;
		}
		else
		{
			tx_word = 0;
		}
		i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);
		intel_hdmi_common_i2c_wait_busy(instance);
		int ctr = 0;
		while((intel_hdmi_common_i2c_receive_data_fill(instance) == 0) && (ctr++ < INTEL_HDMI_COMMON_I2C_WAIT_TIMEOUT_MAX_US))
		{
			i2c_wait_us(1);
		}

		*(data+i) = i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_RX_DATA);
	}
}

void intel_hdmi_common_i2c_burst_read16_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t* reg, uint8_t burst_size, uint8_t* data)
{
	if(instance == NULL)
		return;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write 16bit register address
	tx_word = *reg;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);
	tx_word = *(reg+1);
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write address for reading
	tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_READ_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	for (int i=0; i<burst_size; i++)
	{
		// read data
		if (i==burst_size-1)
		{
			tx_word = INTEL_HDMI_COMMON_I2C_STOP_FLAG;
		}
		else
		{
			tx_word = 0;
		}
		i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);
		intel_hdmi_common_i2c_wait_busy(instance);
		int ctr = 0;
		while((intel_hdmi_common_i2c_receive_data_fill(instance) == 0) && (ctr++ < INTEL_HDMI_COMMON_I2C_WAIT_TIMEOUT_MAX_US))
		{
			i2c_wait_us(1);
		}

		*(data+i) = i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_RX_DATA);
	}
}

void intel_hdmi_common_i2c_burst_write_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t reg, uint8_t burst_size, uint8_t* data)
{
	if(instance == NULL)
		return;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write register address
	tx_word = reg;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write data
	for (int i=0; i<burst_size; i++)
	{
		// read data
		if (i==burst_size-1)
		{
			tx_word = INTEL_HDMI_COMMON_I2C_STOP_FLAG;
		}
		else
		{
			tx_word = *(data+i) | INTEL_HDMI_COMMON_I2C_STOP_FLAG;
		}
		i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);
		intel_hdmi_common_i2c_wait_busy(instance);
	}
}

void intel_hdmi_common_i2c_burst_write16_extended(intel_hdmi_common_i2c_instance_t* instance, uint8_t address, uint8_t* reg, uint8_t burst_size, uint8_t* data)
{
	if(instance == NULL)
		return;

	intel_hdmi_common_i2c_wait_busy(instance);

	intel_hdmi_common_i2c_clear_isr(instance);

	// write address
	uint32_t tx_word = (address << 1) | INTEL_HDMI_COMMON_I2C_WRITE_FLAG | INTEL_HDMI_COMMON_I2C_START_FLAG;
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write register address
	tx_word = *(reg);
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	tx_word = *(reg+1);
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);

	// write data
	for (int i=0; i<burst_size; i++)
	{
		// read data
		if (i==burst_size-1)
		{
			tx_word = INTEL_HDMI_COMMON_I2C_STOP_FLAG;
		}
		else
		{
			tx_word = *(data+i) | INTEL_HDMI_COMMON_I2C_STOP_FLAG;
		}
		i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD, tx_word);
		intel_hdmi_common_i2c_wait_busy(instance);
	}
}

void intel_hdmi_common_i2c_wait_busy(intel_hdmi_common_i2c_instance_t* instance)
{
	int32_t ctr = 0;
	while((intel_hdmi_common_i2c_transfer_command_fill(instance) > 0) && (ctr++ < INTEL_HDMI_COMMON_I2C_WAIT_TIMEOUT_MAX_US))
	{
		i2c_wait_us(1);
	}

}

uint32_t intel_hdmi_common_i2c_transfer_command_fill(intel_hdmi_common_i2c_instance_t* instance)
{
   return i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_TFR_CMD_FIFO_LEVEL);
}

uint32_t intel_hdmi_common_i2c_receive_data_fill(intel_hdmi_common_i2c_instance_t* instance)
{
   return i2c_read_reg(instance, INTEL_HDMI_COMMON_I2C_RX_DATA_FIFO_LEVEL);
}

void intel_hdmi_common_i2c_clear_isr(intel_hdmi_common_i2c_instance_t* instance)
{
	// Clear NACK_DET and ARBLOST_DET
	i2c_write_reg(instance, INTEL_HDMI_COMMON_I2C_ISR, (1 << 2) | (1 << 3));
}
