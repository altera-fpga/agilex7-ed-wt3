################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

load_package vds
# Visual Design Studio builder for the HPS subsystem.
#
# Derived from vds::export_system on the systems that vds::import_pd_system
# converted out of the Platform Designer wt3_pipeline.qsys/hps_subsys.qsys.
# Hand edits are limited to "-force" on
# vds::create_system so the script is re-runnable.
#
# Runnable standalone with a Quartus project open, or via
# scripts/vds/create_system.tcl which builds every subsystem in order.
# 
regexp {[\.0-9]+} $quartus(version) import_release
if {![string match "26.3*" $import_release]} {
	post_message -type error "This script is validated for Quartus Prime Pro 26.3, not \"$import_release\".\n\tOpen, upgrade, and validate the original system in VDS to ensure design correctness."
	return
}
proc get_current_hier {} {
set current_hier [vds::get_current_hier]
if {$current_hier == "|"} {
	set current_hier ""
}
return $current_hier
}

vds::create_system hps_subsys -force
vds::create_cell -vlnv altera.com:ip:altera_emif_cal:2.8.1 emif_cal
vds::create_cell -properties { parameters:BOARD_DDR4_IS_SKEW_WITHIN_DQS_DESKEWED {true} parameters:DIAG_HMC_HRC {OFF} parameters:MEM_DDR4_BANK_GROUP_WIDTH {1} parameters:MEM_DDR4_FORMAT_ENUM {MEM_FORMAT_DISCRETE} parameters:MEM_DDR4_ROW_ADDR_WIDTH {17} parameters:MEM_DDR4_RTT_NOM_ENUM {DDR4_RTT_NOM_ODT_DISABLED} parameters:MEM_DDR4_RTT_PARK {DDR4_RTT_PARK_RZQ_4} parameters:MEM_DDR4_SPEEDBIN_ENUM {DDR4_SPEEDBIN_3200} parameters:MEM_DDR4_TCCD_L_CYC {8} parameters:MEM_DDR4_TCL {22} parameters:MEM_DDR4_TDQSCK_PS {170} parameters:MEM_DDR4_TDQSQ_UI {0.18} parameters:MEM_DDR4_TFAW_NS {30.0} parameters:MEM_DDR4_TIH_DC_MV {65} parameters:MEM_DDR4_TIH_PS {65} parameters:MEM_DDR4_TIS_AC_MV {90} parameters:MEM_DDR4_TIS_PS {40} parameters:MEM_DDR4_TQH_UI {0.74} parameters:MEM_DDR4_TQSH_CYC {0.4} parameters:MEM_DDR4_TRCD_NS {13.75} parameters:MEM_DDR4_TRFC_DLR_NS {350.0} parameters:MEM_DDR4_TRFC_NS {350.0} parameters:MEM_DDR4_TRP_NS {13.75} parameters:MEM_DDR4_TRRD_L_CYC {8} parameters:MEM_DDR4_TRRD_S_CYC {7} parameters:MEM_DDR4_TWTR_L_CYC {12} parameters:MEM_DDR4_TWTR_S_CYC {4} parameters:MEM_DDR4_USE_DEFAULT_ODT {false} parameters:MEM_DDR4_WTCL {18} parameters:MEM_DDR4_W_ODT0_1X1 {{off}} parameters:PHY_DDR4_DEFAULT_IO {false} parameters:PHY_DDR4_DEFAULT_REF_CLK_FREQ {false} parameters:PHY_DDR4_MEM_CLK_FREQ_MHZ {1333.33} parameters:PHY_DDR4_USER_AC_IO_STD_ENUM {IO_STD_SSTL_12} parameters:PHY_DDR4_USER_AC_MODE_ENUM {OUT_OCT_40_CAL} parameters:PHY_DDR4_USER_CK_IO_STD_ENUM {IO_STD_SSTL_12} parameters:PHY_DDR4_USER_CK_MODE_ENUM {OUT_OCT_40_CAL} parameters:PHY_DDR4_USER_DATA_IN_MODE_ENUM {IN_OCT_60_CAL} parameters:PHY_DDR4_USER_DATA_IO_STD_ENUM {IO_STD_POD_12} parameters:PHY_DDR4_USER_DATA_OUT_MODE_ENUM {OUT_OCT_34_CAL} parameters:PHY_DDR4_USER_PLL_REF_CLK_IO_STD_ENUM {IO_STD_TRUE_DIFF_SIGNALING} parameters:PHY_DDR4_USER_REF_CLK_FREQ_MHZ {166.666} parameters:PHY_DDR4_USER_RZQ_IO_STD_ENUM {IO_STD_CMOS_12}  } -vlnv altera.com:ip:altera_emif_fm_hps:2.8.1 emif_fm_hps
vds::create_cell -properties { parameters:EXPLICIT_CLOCK_RATE {100000000}  } -vlnv altera.com:ip:altera_clock_bridge:19.2.0 fpga_axi_clk_bridge
vds::create_cell -vlnv altera.com:ip:altera_reset_bridge:19.2.0 fpga_axi_rst_bridge
vds::create_cell -properties { parameters:EMAC0_Mode {RGMII_with_MDIO} parameters:EMAC0_PinMuxing {IO} parameters:EMIF_DDR_WIDTH {64} parameters:F2SINTERRUPT_Enable {true} parameters:F2S_ADDRESS_WIDTH {38} parameters:F2S_Width {5} parameters:HPS_IO_Enable {{USB0:CLK} {USB0:STP} {USB0:DIR} {USB0:DATA0} {USB0:DATA1} {USB0:NXT} {USB0:DATA2} {USB0:DATA3} {USB0:DATA4} {USB0:DATA5} {USB0:DATA6} {USB0:DATA7} {EMAC0:TX_CLK} {EMAC0:TX_CTL} {EMAC0:RX_CLK} {EMAC0:RX_CTL} {EMAC0:TXD0} {EMAC0:TXD1} {EMAC0:RXD0} {EMAC0:RXD1} {EMAC0:TXD2} {EMAC0:TXD3} {EMAC0:RXD2} {EMAC0:RXD3} {GPIO} {GPIO} {UART0:TX} {UART0:RX} {GPIO} {GPIO} {I2C1:SDA} {I2C1:SCL} {JTAG:TCK} {JTAG:TMS} {JTAG:TDO} {JTAG:TDI} {SDMMC:D0} {SDMMC:CMD} {SDMMC:CCLK} {SDMMC:D1} {SDMMC:D2} {SDMMC:D3} {HPS_OSC_CLK} {GPIO} {GPIO} {GPIO} {MDIO0:MDIO} {MDIO0:MDC}} parameters:I2C1_Mode {default} parameters:I2C1_PinMuxing {IO} parameters:IO_OUTPUT_DELAY12 {45} parameters:MPU_EVENTS_Enable {false} parameters:S2F_Width {0} parameters:SDMMC_Mode {4-bit} parameters:SDMMC_PinMuxing {IO} parameters:STM_Enable {true} parameters:UART0_Mode {No_flow_control} parameters:UART0_PinMuxing {IO} parameters:USB0_Mode {default} parameters:USB0_PinMuxing {IO} parameters:watchdog_reset {true}  } -vlnv altera.com:ip:intel_agilex_hps:25.0.0 hps
vds::create_cell -properties { parameters:EXPLICIT_CLOCK_RATE {100000000}  } -vlnv altera.com:ip:altera_clock_bridge:19.2.0 hps_axi_clk_bridge
vds::create_cell -vlnv altera.com:ip:altera_reset_bridge:19.2.0 hps_axi_rst_bridge
vds::create_cell -properties { parameters:BURST_ENABLE {1} parameters:DATA_FIFO_DEPTH {256} parameters:DATA_WIDTH {512} parameters:DESCRIPTOR_FIFO_DEPTH {32} parameters:ENHANCED_FEATURES {1} parameters:FIX_ADDRESS_WIDTH {38} parameters:MAX_BURST_COUNT {16} parameters:MAX_BYTE {4194304} parameters:NO_BYTEENABLES {1} parameters:USE_FIX_ADDRESS_WIDTH {1}  } -vlnv altera.com:ip:altera_msgdma:19.3.4 hps_subsys_msgdma
vds::create_cell -properties { parameters:C_BASEADDR {0x0000} parameters:C_CAP0_BASE {0x00110000} parameters:C_CAP0_SIZE {128} parameters:C_CAP0_TYPE {357} parameters:C_CAP0_VERSION {1} parameters:C_CAP100_BASE {0x00000000} parameters:C_CAP101_BASE {0x00000000} parameters:C_CAP102_BASE {0x00000000} parameters:C_CAP103_BASE {0x00000000} parameters:C_CAP104_BASE {0x00000000} parameters:C_CAP105_BASE {0x00000000} parameters:C_CAP106_BASE {0x00000000} parameters:C_CAP107_BASE {0x00000000} parameters:C_CAP108_BASE {0x00000000} parameters:C_CAP109_BASE {0x00000000} parameters:C_CAP10_BASE {0x00121400} parameters:C_CAP10_SIZE {256} parameters:C_CAP10_TYPE {1106} parameters:C_CAP10_VERSION {1} parameters:C_CAP110_BASE {0x00000000} parameters:C_CAP111_BASE {0x00000000} parameters:C_CAP112_BASE {0x00000000} parameters:C_CAP113_BASE {0x00000000} parameters:C_CAP114_BASE {0x00000000} parameters:C_CAP115_BASE {0x00000000} parameters:C_CAP116_BASE {0x00000000} parameters:C_CAP117_BASE {0x00000000} parameters:C_CAP118_BASE {0x00000000} parameters:C_CAP119_BASE {0x00000000} parameters:C_CAP11_BASE {0x00140000} parameters:C_CAP11_SIZE {32768} parameters:C_CAP11_TYPE {1105} parameters:C_CAP11_VERSION {1} parameters:C_CAP120_BASE {0x00000000} parameters:C_CAP121_BASE {0x00000000} parameters:C_CAP122_BASE {0x00000000} parameters:C_CAP123_BASE {0x00000000} parameters:C_CAP124_BASE {0x00000000} parameters:C_CAP125_BASE {0x00000000} parameters:C_CAP126_BASE {0x00000000} parameters:C_CAP127_BASE {0x00000000} parameters:C_CAP12_BASE {0x00160000} parameters:C_CAP12_SIZE {256} parameters:C_CAP12_TYPE {1107} parameters:C_CAP12_VERSION {1} parameters:C_CAP13_BASE {0x00109600} parameters:C_CAP13_SIZE {16} parameters:C_CAP13_TYPE {526} parameters:C_CAP13_VERSION {1} parameters:C_CAP14_BASE {0x00109680} parameters:C_CAP14_ID_COMPONENT {1} parameters:C_CAP14_SIZE {16} parameters:C_CAP14_TYPE {526} parameters:C_CAP14_VERSION {1} parameters:C_CAP15_BASE {0x00109640} parameters:C_CAP15_SIZE {4} parameters:C_CAP15_TYPE {528} parameters:C_CAP15_VERSION {1} parameters:C_CAP16_BASE {0x00109240} parameters:C_CAP16_ID_COMPONENT {1} parameters:C_CAP16_SIZE {4} parameters:C_CAP16_TYPE {528} parameters:C_CAP16_VERSION {1} parameters:C_CAP17_BASE {0x00109200} parameters:C_CAP17_ID_COMPONENT {1} parameters:C_CAP17_SIZE {4} parameters:C_CAP17_TYPE {528} parameters:C_CAP18_BASE {0x00109210} parameters:C_CAP18_ID_COMPONENT {2} parameters:C_CAP18_SIZE {4} parameters:C_CAP18_TYPE {528} parameters:C_CAP19_BASE {0x00108600} parameters:C_CAP19_SIZE {128} parameters:C_CAP19_TYPE {564} parameters:C_CAP19_VERSION {1} parameters:C_CAP1_BASE {0x00109000} parameters:C_CAP1_SIZE {128} parameters:C_CAP1_TYPE {558} parameters:C_CAP1_VERSION {1} parameters:C_CAP20_BASE {0x00109400} parameters:C_CAP20_SIZE {128} parameters:C_CAP20_TYPE {569} parameters:C_CAP20_VERSION {1} parameters:C_CAP21_BASE {0x00000000} parameters:C_CAP22_BASE {0x00000000} parameters:C_CAP23_BASE {0x00000000} parameters:C_CAP24_BASE {0x00000000} parameters:C_CAP25_BASE {0x00000000} parameters:C_CAP26_BASE {0x00000000} parameters:C_CAP27_BASE {0x00000000} parameters:C_CAP28_BASE {0x00000000} parameters:C_CAP29_BASE {0x00000000} parameters:C_CAP2_BASE {0x00108c00} parameters:C_CAP2_SIZE {128} parameters:C_CAP2_TYPE {559} parameters:C_CAP2_VERSION {1} parameters:C_CAP30_BASE {0x00000000} parameters:C_CAP31_BASE {0x00000000} parameters:C_CAP32_BASE {0x00000000} parameters:C_CAP33_BASE {0x00000000} parameters:C_CAP34_BASE {0x00000000} parameters:C_CAP35_BASE {0x00000000} parameters:C_CAP36_BASE {0x00000000} parameters:C_CAP37_BASE {0x00000000} parameters:C_CAP38_BASE {0x00000000} parameters:C_CAP39_BASE {0x00000000} parameters:C_CAP3_BASE {0x00108e00} parameters:C_CAP3_ID_COMPONENT {1} parameters:C_CAP3_SIZE {128} parameters:C_CAP3_TYPE {559} parameters:C_CAP3_VERSION {1} parameters:C_CAP40_BASE {0x00000000} parameters:C_CAP41_BASE {0x00000000} parameters:C_CAP42_BASE {0x00000000} parameters:C_CAP43_BASE {0x00000000} parameters:C_CAP44_BASE {0x00000000} parameters:C_CAP45_BASE {0x00000000} parameters:C_CAP46_BASE {0x00000000} parameters:C_CAP47_BASE {0x00000000} parameters:C_CAP48_BASE {0x00000000} parameters:C_CAP49_BASE {0x00000000} parameters:C_CAP4_BASE {0x00108a00} parameters:C_CAP4_SIZE {128} parameters:C_CAP4_TYPE {573} parameters:C_CAP4_VERSION {1} parameters:C_CAP50_BASE {0x00000000} parameters:C_CAP51_BASE {0x00000000} parameters:C_CAP52_BASE {0x00000000} parameters:C_CAP53_BASE {0x00000000} parameters:C_CAP54_BASE {0x00000000} parameters:C_CAP55_BASE {0x00000000} parameters:C_CAP56_BASE {0x00000000} parameters:C_CAP57_BASE {0x00000000} parameters:C_CAP58_BASE {0x00000000} parameters:C_CAP59_BASE {0x00000000} parameters:C_CAP5_BASE {0x00108000} parameters:C_CAP5_SIZE {256} parameters:C_CAP5_TYPE {563} parameters:C_CAP5_VERSION {1} parameters:C_CAP60_BASE {0x00000000} parameters:C_CAP61_BASE {0x00000000} parameters:C_CAP62_BASE {0x00000000} parameters:C_CAP63_BASE {0x00000000} parameters:C_CAP64_BASE {0x00000000} parameters:C_CAP65_BASE {0x00000000} parameters:C_CAP66_BASE {0x00000000} parameters:C_CAP67_BASE {0x00000000} parameters:C_CAP68_BASE {0x00000000} parameters:C_CAP69_BASE {0x00000000} parameters:C_CAP6_BASE {0x00108400} parameters:C_CAP6_SIZE {128} parameters:C_CAP6_TYPE {355} parameters:C_CAP6_VERSION {1} parameters:C_CAP70_BASE {0x00000000} parameters:C_CAP71_BASE {0x00000000} parameters:C_CAP72_BASE {0x00000000} parameters:C_CAP73_BASE {0x00000000} parameters:C_CAP74_BASE {0x00000000} parameters:C_CAP75_BASE {0x00000000} parameters:C_CAP76_BASE {0x00000000} parameters:C_CAP77_BASE {0x00000000} parameters:C_CAP78_BASE {0x00000000} parameters:C_CAP79_BASE {0x00000000} parameters:C_CAP7_BASE {0x00108800} parameters:C_CAP7_SIZE {128} parameters:C_CAP7_TYPE {566} parameters:C_CAP7_VERSION {1} parameters:C_CAP80_BASE {0x00000000} parameters:C_CAP81_BASE {0x00000000} parameters:C_CAP82_BASE {0x00000000} parameters:C_CAP83_BASE {0x00000000} parameters:C_CAP84_BASE {0x00000000} parameters:C_CAP85_BASE {0x00000000} parameters:C_CAP86_BASE {0x00000000} parameters:C_CAP87_BASE {0x00000000} parameters:C_CAP88_BASE {0x00000000} parameters:C_CAP89_BASE {0x00000000} parameters:C_CAP8_BASE {0x00100000} parameters:C_CAP8_SIZE {4096} parameters:C_CAP8_TYPE {367} parameters:C_CAP8_VERSION {1} parameters:C_CAP90_BASE {0x00000000} parameters:C_CAP91_BASE {0x00000000} parameters:C_CAP92_BASE {0x00000000} parameters:C_CAP93_BASE {0x00000000} parameters:C_CAP94_BASE {0x00000000} parameters:C_CAP95_BASE {0x00000000} parameters:C_CAP96_BASE {0x00000000} parameters:C_CAP97_BASE {0x00000000} parameters:C_CAP98_BASE {0x00000000} parameters:C_CAP99_BASE {0x00000000} parameters:C_CAP9_BASE {0x00180000} parameters:C_CAP9_SIZE {32768} parameters:C_CAP9_TYPE {1104} parameters:C_CAP9_VERSION {1} parameters:C_NEXT {0x00000000} parameters:C_NUM_CAPS {17}  } -vlnv altera.com:ip:intel_offset_capability:1.1 intel_offset_capability
vds::create_cell -properties { parameters:ADDRESS_WIDTH {20}  } -vlnv altera.com:ip:altera_avalon_mm_bridge:20.1.0 mm_bridge
vds::connect_interface_net -dest emif_cal|emif_calbus_0 -src emif_fm_hps|emif_calbus
vds::connect_interface_net -dest emif_fm_hps|hps_emif -src hps|hps_emif
vds::connect_interface_net -dest hps_subsys_msgdma|csr_irq -src hps|f2h_irq0
vds::set_interrupt_irq -connection hps.f2h_irq0/hps_subsys_msgdma.csr_irq 0
vds::connect_interface_net -dest hps|f2h_axi_slave -src hps_subsys_msgdma|mm_read
vds::assign_base_address -connection hps_subsys_msgdma.mm_read/hps.f2h_axi_slave 0x0000
vds::connect_interface_net -dest intel_offset_capability|av_mm_control_agent -src hps|h2f_lw_axi_master
vds::assign_base_address -connection hps.h2f_lw_axi_master/intel_offset_capability.av_mm_control_agent 0x0000
vds::connect_interface_net -dest hps_subsys_msgdma|csr -src hps|h2f_lw_axi_master
vds::assign_base_address -connection hps.h2f_lw_axi_master/hps_subsys_msgdma.csr 0x00020000
vds::connect_interface_net -dest hps_subsys_msgdma|descriptor_slave -src hps|h2f_lw_axi_master
vds::assign_base_address -connection hps.h2f_lw_axi_master/hps_subsys_msgdma.descriptor_slave 0x00030000
vds::connect_interface_net -dest mm_bridge|s0 -src hps|h2f_lw_axi_master
vds::assign_base_address -connection hps.h2f_lw_axi_master/mm_bridge.s0 0x00100000
vds::lock_base_address -interface intel_offset_capability|av_mm_control_agent
vds::lock_base_address -interface mm_bridge|s0
vds::export_interface_pin mm_bridge|m0 hps_mm_bridge_m0
vds::export_interface_pin hps_subsys_msgdma|mm_write hps_msgdma_mm_write
vds::export_interface_pin hps|hps_io hps_io
vds::export_interface_pin hps|h2f_cs intel_agilex_hps_h2f_cs
vds::export_interface_pin emif_fm_hps|mem emif_hps_mem
vds::connect_net -src emif_cal|emif_calbus_clk -dest emif_fm_hps|emif_calbus_clk
vds::export_pin emif_fm_hps|oct emif_hps_oct
vds::export_pin emif_fm_hps|pll_ref_clk emif_hps_pll_ref_clk
vds::connect_net -src fpga_axi_clk_bridge|out_clk -dest fpga_axi_rst_bridge|clk
vds::connect_net -src fpga_axi_clk_bridge|out_clk -dest hps_subsys_msgdma|clock
vds::connect_net -src fpga_axi_clk_bridge|out_clk -dest hps|f2h_axi_clock
vds::export_pin fpga_axi_clk_bridge|in_clk fpga_axi_clk_bridge_in_clk
vds::connect_net -src fpga_axi_rst_bridge|out_reset -dest hps|f2h_axi_reset
vds::connect_net -src fpga_axi_rst_bridge|out_reset -dest hps_subsys_msgdma|reset_n
vds::export_pin fpga_axi_rst_bridge|in_reset fpga_axi_rst_bridge_in_rst
vds::export_pin hps|h2f_reset h2f_reset
vds::export_pin hps|h2f_watchdog_rst wd_reset
vds::connect_net -src hps_axi_clk_bridge|out_clk -dest intel_offset_capability|av_mm_control_agent_clock
vds::connect_net -src hps_axi_clk_bridge|out_clk -dest hps_axi_rst_bridge|clk
vds::connect_net -src hps_axi_clk_bridge|out_clk -dest mm_bridge|clk
vds::connect_net -src hps_axi_clk_bridge|out_clk -dest hps|h2f_lw_axi_clock
vds::export_pin hps_axi_clk_bridge|in_clk hps_axi_clk_bridge_in_clk
vds::connect_net -src hps_axi_rst_bridge|out_reset -dest intel_offset_capability|av_mm_control_agent_clock_reset
vds::connect_net -src hps_axi_rst_bridge|out_reset -dest hps|h2f_lw_axi_reset
vds::connect_net -src hps_axi_rst_bridge|out_reset -dest mm_bridge|reset
vds::export_pin hps_axi_rst_bridge|in_reset hps_axi_rst_bridge_in_rst
vds::export_pin hps|f2h_stm_hw_events intel_agilex_hps_f2h_stm_hw_events
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } hps.h2f_lw_axi_master
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } hps_subsys_msgdma.mm_read
vds::validate_system
vds::save_system hps_subsys
vds::close_system hps_subsys
