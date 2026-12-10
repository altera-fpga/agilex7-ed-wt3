# (C) 2001-2025 Altera Corporation. All rights reserved.
# Your use of Altera Corporation's design tools, logic functions and other 
# software and tools, and its AMPP partner logic functions, and any output 
# files from any of the foregoing (including device programming or simulation 
# files), and any associated documentation or information are expressly subject 
# to the terms and conditions of the Altera Program License Subscription 
# Agreement, Altera IP License Agreement, or other applicable 
# license agreement, including, without limitation, that your use is for the 
# sole purpose of programming logic devices manufactured by Altera and sold by 
# Altera or its authorized distributors.  Please refer to the applicable 
# agreement for further details.



set_time_format -unit ns -decimal_places 3

create_clock -name {rx_tmds_clk} -period "340Mhz" [get_pins {agx_hdmi*_demo_auto_tiles|*|hdpldadapt_rx_chnl_*|pld_pma_internal_clk*_hioint}]
#create_clock -name {tx_tmds_clk} -period "340Mhz" [get_pins {agx_hdmi*_demo_auto_tiles|*|hdpldadapt_rx_chnl_21|pld_pma_internal_clk2_hioint}]
create_clock -name {fpga_sgpio_clk} -period "100Mhz" [get_ports {fpga_sgpio_clk}]
create_clock -name {core_vidclk_tx} -period "222.75Mhz" [get_ports {core_vidclk_tx}]
#create_clock -name {core_refclk_100} -period "100Mhz" [get_ports {core_refclk_100}]
create_clock -name {fgt_refclk_frl} -period "100Mhz" [get_ports {fgt_refclk_frl}]
create_clock -name {fgt_refclk_tmds_rx} -period "340Mhz" [get_ports {fgt_refclk_tmds_rx}]
create_clock -name {fgt_refclk_tmds_tx} -period "340Mhz" [get_ports {fgt_refclk_tmds_tx}]

derive_clock_uncertainty

#**************************************************************
# Set Input / Output Delay
#**************************************************************

set_input_delay  -clock fpga_sgpio_clk 5.0 [get_ports fpga_sgpi]
set_input_delay  -clock fpga_sgpio_clk 5.0 [get_ports fpga_sgpio_sync]
set_output_delay -clock fpga_sgpio_clk 5.0 [get_ports fpga_sgpo*]

# Default values for I2C interfaces as slow enough to be irrelevant

create_clock -name {hdmi_rx_i2c_scl}      -period "400Khz" [get_ports {hdmi_rx_i2c_scl}]
create_clock -name {hdmi_tx_i2c_scl}      -period "400Khz" [get_ports {hdmi_tx_i2c_scl}]
create_clock -name {hdmi_txclk_i2c_scl}   -period "400Khz" [get_ports {hdmi_txclk_i2c_scl}]
create_clock -name {hdmi_tx_ti_i2c_scl}   -period "400Khz" [get_ports {hdmi_tx_ti_i2c_scl}]

set_input_delay  -clock [get_clocks hdmi_rx_i2c_scl]     100 [get_ports hdmi_rx_i2c_sda]
set_output_delay  -clock [get_clocks hdmi_rx_i2c_scl]    100 [get_ports hdmi_rx_i2c_sda]

set_input_delay  -clock [get_clocks hdmi_tx_i2c_scl]     100 [get_ports hdmi_tx_i2c_sda]
set_output_delay  -clock [get_clocks hdmi_tx_i2c_scl]    100 [get_ports hdmi_tx_i2c_sda]

set_input_delay  -clock [get_clocks hdmi_txclk_i2c_scl]  100 [get_ports hdmi_txclk_i2c_sda]
set_output_delay  -clock [get_clocks hdmi_txclk_i2c_scl] 100 [get_ports hdmi_txclk_i2c_sda]

set_input_delay  -clock [get_clocks hdmi_tx_ti_i2c_scl]  100 [get_ports hdmi_tx_ti_i2c_sda]
set_output_delay  -clock [get_clocks hdmi_tx_ti_i2c_scl] 100 [get_ports hdmi_tx_ti_i2c_sda]

set_clock_groups -asynchronous -group [get_clocks hdmi_rx_i2c_scl]
set_clock_groups -asynchronous -group [get_clocks hdmi_tx_i2c_scl]
set_clock_groups -asynchronous -group [get_clocks hdmi_txclk_i2c_scl]
set_clock_groups -asynchronous -group [get_clocks hdmi_tx_ti_i2c_scl]

## *********************************************************************************
## False paths 
## *********************************************************************************
# No timing requirement to the hpd pins and +5V pin.
set_false_path -to {get_ports hdmi_rx_hpd}
set_false_path -from {get_ports hdmi_5v_detect_n}
set_false_path -to {get_ports hdmi_tx_5v}
set_false_path -from {get_ports hdmi_tx_hpd_n}

set_false_path -from [get_keepers {*clk_tmds_freq*count_refclock[*]}] -to [get_keepers {*clk_tmds_freq*refclock_measure_min2[*]}]
set_false_path -from [get_keepers {*clk_tmds_freq*gate}] -to [get_keepers {*clk_tmds_freq*gate_min2}]
set_false_path -from [get_keepers {*clk_tmds_freq*capture}] -to [get_keepers {*clk_tmds_freq*capture_d}]
set_false_path -from [get_keepers {*clk_tmds_freq*sig_o_reg}] -to [get_keepers {*clk_tmds_freq*sig_o_d}]

set_false_path -from [get_keepers {*txphy_clk_freq_measure*count_refclock[*]}] -to [get_keepers {*txphy_clk_freq_measure*refclock_measure_min2[*]}]
set_false_path -from [get_keepers {*txphy_clk_freq_measure*gate}] -to [get_keepers {*txphy_clk_freq_measure*gate_min2}]
set_false_path -from [get_keepers {*txphy_clk_freq_measure*capture}] -to [get_keepers {*txphy_clk_freq_measure*capture_d}]
set_false_path -from [get_keepers {*txphy_clk_freq_measure*sig_o_reg}] -to [get_keepers {*txphy_clk_freq_measure*sig_o_d}]

#set_false_path -to auto_fab_0|alt_sld_fab_0|alt_sld_fab_0|auto_signaltap_auto_signaltap_*|sld_signaltap_inst|acq_*_in_reg[*]
#set_false_path -to auto_fab_0|alt_sld_fab_0|alt_sld_fab_0|auto_signaltap_auto_signaltap_*|sld_signaltap_inst|sld_signaltap_body|sld_signaltap_body|*

apply_sdc_dcfifo "u_wt3_pipeline|hdmi_tx_phy|hdmi_tx_phy|TXPHY_GEN[3].tx_dcfifo"
apply_sdc_dcfifo "u_wt3_pipeline|hdmi_tx_phy|hdmi_tx_phy|TXPHY_GEN[2].tx_dcfifo"
apply_sdc_dcfifo "u_wt3_pipeline|hdmi_tx_phy|hdmi_tx_phy|TXPHY_GEN[1].tx_dcfifo"
apply_sdc_dcfifo "u_wt3_pipeline|hdmi_tx_phy|hdmi_tx_phy|TXPHY_GEN[0].tx_dcfifo"

apply_sdc_dcfifo "u_wt3_pipeline|hdmi_rx_phy|hdmi_rx_phy|RXPHY_GEN[3].rx_dcfifo"

apply_sdc_dcfifo "u_wt3_pipeline|hdmi_rx_phy|hdmi_rx_phy|RXPHY_GEN[2].rx_dcfifo"
apply_sdc_dcfifo "u_wt3_pipeline|hdmi_rx_phy|hdmi_rx_phy|RXPHY_GEN[1].rx_dcfifo"
apply_sdc_dcfifo "u_wt3_pipeline|hdmi_rx_phy|hdmi_rx_phy|RXPHY_GEN[0].rx_dcfifo"

set_false_path -to [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_tx_phy|hdmi_tx_phy|TXPHY_GEN[*].tx_dcfifo|auto_generated|rdaclr|dffe*[0]}]
set_false_path -to [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_rx_phy|hdmi_rx_phy|RXPHY_GEN[*].rx_dcfifo|auto_generated|rdaclr|dffe*[0]}]
set_false_path -to [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_tx_phy|hdmi_tx_phy|TXPHY_GEN[*].tx_dcfifo|auto_generated|wraclr|dffe*[0]}]
set_false_path -to [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_rx_phy|hdmi_rx_phy|RXPHY_GEN[*].rx_dcfifo|auto_generated|wraclr|dffe*[0]}]


set_false_path -from [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_tx|hdmi_tx|u_intel_hdmi_tx_interrupt|irq_hshake_ack[0]}] -to [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_tx|hdmi_tx|u_intel_hdmi_tx_interrupt|irq_hshake_ack_meta[0]}]
set_false_path -from [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_tx|hdmi_tx|u_intel_hdmi_tx_interrupt|irq_hshake_set[0]}] -to [get_keepers -no_duplicates {u_wt3_pipeline|hdmi_tx|hdmi_tx|u_intel_hdmi_tx_interrupt|irq_hshake_set_meta[0]}]

