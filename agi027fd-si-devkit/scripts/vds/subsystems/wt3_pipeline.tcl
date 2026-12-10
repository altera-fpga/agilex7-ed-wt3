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
# Visual Design Studio builder for the top-level WT3 pipeline.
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

vds::create_system wt3_pipeline -force
vds::create_cell -properties { parameters:BURSTCOUNT_WIDTH {4} parameters:DATA_WIDTH {512} parameters:ENABLE_SLAVE_PORT {false} parameters:MASTER_ADDRESS_WIDTH {34} parameters:MAX_PENDING_READS {64} parameters:SLAVE_ADDRESS_WIDTH {26}  } -vlnv altera.com:ip:altera_address_span_extender:19.2.1 address_span_extender_warp_dimm
vds::create_cell -properties { parameters:gui_frac_multiply_factor {1} parameters:gui_fractional_cout {32} parameters:gui_location_type {Fabric-Feeding} parameters:gui_number_of_clocks {2} parameters:gui_output_clock_frequency0 {200.0} parameters:gui_output_clock_frequency1 {600.0} parameters:gui_output_clock_frequency_ps0 {5000.0} parameters:gui_output_clock_frequency_ps1 {1666.667} parameters:gui_pll_bandwidth_preset {Medium} parameters:gui_pll_type {S10_Simple} parameters:gui_simulation_type {false} parameters:hp_qsys_scripting_mode {false}  } -vlnv altera.com:ip:altera_iopll:21.1.0 axis_clock_pll
vds::create_cell -properties { parameters:BOARD_DDR4_IS_SKEW_WITHIN_DQS_DESKEWED {true} parameters:CTRL_DDR4_ECC_EN {true} parameters:CTRL_DDR4_POST_REFRESH_EN {true} parameters:DIAG_DDR4_EX_DESIGN_ISSP_EN {false} parameters:MEM_DDR4_ALERT_N_PLACEMENT_ENUM {DDR4_ALERT_N_PLACEMENT_FM_LANE3} parameters:MEM_DDR4_DM_EN {false} parameters:MEM_DDR4_DQ_PER_DQS {4} parameters:MEM_DDR4_FORMAT_ENUM {MEM_FORMAT_RDIMM} parameters:MEM_DDR4_READ_DBI {false} parameters:MEM_DDR4_ROW_ADDR_WIDTH {17} parameters:MEM_DDR4_SPEEDBIN_ENUM {DDR4_SPEEDBIN_3200} parameters:MEM_DDR4_TCCD_L_CYC {7} parameters:MEM_DDR4_TCL {20} parameters:MEM_DDR4_TDIVW_TOTAL_UI {0.23} parameters:MEM_DDR4_TDQSCK_PS {160} parameters:MEM_DDR4_TDQSQ_UI {0.2} parameters:MEM_DDR4_TFAW_NS {12.0} parameters:MEM_DDR4_TIH_DC_MV {65} parameters:MEM_DDR4_TIH_PS {65} parameters:MEM_DDR4_TIS_AC_MV {90} parameters:MEM_DDR4_TIS_PS {40} parameters:MEM_DDR4_TQH_UI {0.7} parameters:MEM_DDR4_TQSH_CYC {0.4} parameters:MEM_DDR4_TRCD_NS {13.75} parameters:MEM_DDR4_TRFC_NS {350.0} parameters:MEM_DDR4_TRP_NS {13.75} parameters:MEM_DDR4_TRRD_L_CYC {7} parameters:MEM_DDR4_TWTR_L_CYC {10} parameters:MEM_DDR4_TWTR_S_CYC {4} parameters:MEM_DDR4_VDIVW_TOTAL {110} parameters:MEM_DDR4_WTCL {18} parameters:PHY_DDR4_DEFAULT_REF_CLK_FREQ {false} parameters:PHY_DDR4_MEM_CLK_FREQ_MHZ {1333.33} parameters:PHY_DDR4_USER_REF_CLK_FREQ_MHZ {166.666}  } -vlnv altera.com:ip:altera_emif_fm:2.8.1 ddr4_dimm_emif
vds::create_cell -vlnv altera.com:ip:altera_emif_cal:2.8.1 ddr4_emif_cal
vds::create_cell -properties { parameters:DR_DMEM_SIZE {2048} parameters:DR_RECOVERY_ENABLED {Yes}  } -vlnv altera.com:ip:dr_f:12.0.1 dr_f
vds::create_cell -vlnv altera.com:ip:intel_phy_arbiter:1.0.2 hdmi_phy_arbiter
vds::create_cell -properties { parameters:AXIS_VIDEOIF_EN {1} parameters:CLOCKS_ARE_SAME {1} parameters:DIRECTION {rx} parameters:HDMI21_VARIANT {1} parameters:INCLUDE_EDID_RAM {1} parameters:INCLUDE_TRANSCEIVER {1} parameters:PIXELS_PER_CLOCK {8} parameters:RAM_FILEPATH {../../../../../../../src/rtl/altera_hdmi_init_edid.hex} parameters:SUPPORT_FRL {1} parameters:VIDEO_PROTOCOL {vvp_full}  } -vlnv altera.com:ip:altera_hdmi:19.8.0 hdmi_rx
vds::create_cell -properties { parameters:A_DITHER_BITS {0} parameters:BPS_IN {16} parameters:B_DITHER_BITS {0} parameters:G_DITHER_BITS {0} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:PIXELS_IN_PARALLEL {8} parameters:R_DITHER_BITS {0}  } -vlnv altera.com:ip:intel_vvp_pixel_adapter:24.11.0 hdmi_rx_bps_adapter
vds::create_cell -properties { parameters:SYSPLL_FREQ_MHZ {900}  } -vlnv altera.com:ip:intel_hdmi_rx_phy:1.0.5 hdmi_rx_phy
vds::create_cell -properties { parameters:AXIS_VIDEOIF_EN {1} parameters:HDMI21_VARIANT {1} parameters:INCLUDE_EDID_RAM {1} parameters:INCLUDE_TRANSCEIVER {1} parameters:PIXELS_PER_CLOCK {8} parameters:SUPPORT_FRL {1} parameters:VIDEO_PROTOCOL {vvp_full}  } -vlnv altera.com:ip:altera_hdmi:19.8.0 hdmi_tx
vds::create_cell -properties { parameters:A_DITHER_BITS {0} parameters:BPS_IN {10} parameters:BPS_OUT {16} parameters:B_DITHER_BITS {0} parameters:G_DITHER_BITS {0} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:PIXELS_IN_PARALLEL {8} parameters:R_DITHER_BITS {0}  } -vlnv altera.com:ip:intel_vvp_pixel_adapter:24.11.0 hdmi_tx_bps_adapter
vds::create_cell -properties { parameters:SYSPLL_FREQ_MHZ {900}  } -vlnv altera.com:ip:intel_hdmi_tx_phy:1.0.5 hdmi_tx_phy
vds::create_cell -vlnv altera.com:ip:altera_avalon_pio:19.2.4 hps_ftile_pio
vds::create_cell -properties { parameters:DATA_WIDTH {512} parameters:MAX_BURST_SIZE {16} parameters:MAX_PENDING_RESPONSES {64} parameters:USE_AUTO_ADDRESS_WIDTH {1}  } -vlnv altera.com:ip:altera_avalon_mm_bridge:20.1.0 mm_pipeline_bridge
vds::create_cell -properties { parameters:NUM_RESET_INPUTS {2} parameters:SYNC_DEPTH {3}  } -vlnv altera.com:ip:altera_reset_controller:19.2.5 phy_rst_sync
vds::create_cell -properties { parameters:NUM_RESET_INPUTS {1} parameters:OUTPUT_RESET_SYNC_EDGES {both} parameters:SYNC_DEPTH {3}  } -vlnv altera.com:ip:altera_reset_controller:19.2.5 pll_rst
vds::create_cell -properties { parameters:FIFO_DEPTH {32}  } -vlnv altera.com:ip:altera_avalon_i2c:19.2.6 redriver_i2c_master
vds::create_cell -properties { parameters:EXPLICIT_CLOCK_RATE {100000000}  } -vlnv altera.com:ip:altera_clock_bridge:19.2.0 sys_clk
vds::create_cell -properties { parameters:EN_PLL_LOCKED_OUT {1} parameters:NUM_PLL_INPUTS {1}  } -vlnv altera.com:ip:intel_vvp_reset_control:24.4.0 sys_rst
vds::create_cell -properties { parameters:refclk_fgt_always_active_0 {false} parameters:refclk_fgt_always_active_1 {false} parameters:refclk_fgt_always_active_2 {false} parameters:refclk_fgt_coreclk_enable_1 {true} parameters:refclk_fgt_coreclk_enable_2 {true} parameters:refclk_fgt_freq_mhz_0 {100.000000} parameters:refclk_fgt_freq_mhz_txt_1 {0} parameters:refclk_fgt_freq_mhz_txt_2 {0} parameters:refclk_fgt_output_enable_0 {true} parameters:refclk_fgt_output_enable_1 {true} parameters:refclk_fgt_output_enable_2 {true} parameters:syspll_freq_mhz_0 {900} parameters:syspll_mod_0 {User Configuration}  } -vlnv altera.com:ip:systemclk_f:4.0.7 systemclk_f
vds::create_cell -properties { parameters:width {1}  } -vlnv altera.com:ip:altera_avalon_pio:19.2.4 tx_5v_pio_out
vds::create_cell -properties { parameters:FIFO_DEPTH {32}  } -vlnv altera.com:ip:altera_avalon_i2c:19.2.6 txclk_i2c_master
vds::create_cell -properties { parameters:BPS_IN {10} parameters:BPS_OUT {10} parameters:PIXELS_IN_PARALLEL {4} parameters:SEPARATE_SLAVE_CLOCK {1}  } -vlnv altera.com:ip:intel_vvp_3d_lut:24.9.0 vvp_3d_lut
vds::create_cell -properties { parameters:BPS {10} parameters:C_OMNI_CAP_VERSION {1} parameters:HORIZ_ALGORITHM {FILTERED} parameters:HORIZ_ENABLE_LUMA_ADAPT {1} parameters:MAX_WIDTH {8192} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL_IN {4} parameters:PIXELS_IN_PARALLEL_OUT {4} parameters:SUPPORT_420_TO_444 {1} parameters:SUPPORT_444_PASS {1} parameters:VERT_ALGORITHM {FILTERED} parameters:VERT_ENABLE_LUMA_ADAPT {1}  } -vlnv altera.com:ip:intel_vvp_crs:24.10.0 vvp_crs_in
vds::create_cell -properties { parameters:BPS {10} parameters:C_OMNI_CAP_VERSION {1} parameters:ENABLE_DEBUG {1} parameters:HORIZ_ALGORITHM {FILTERED} parameters:MAX_WIDTH {8192} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL_IN {4} parameters:PIXELS_IN_PARALLEL_OUT {2} parameters:RUNTIME_CONTROL {1} parameters:SEPARATE_SLAVE_CLOCK {1} parameters:SUPPORT_422_TO_444 {0} parameters:SUPPORT_444_PASS {1} parameters:SUPPORT_444_TO_420 {1} parameters:SUPPORT_444_TO_422 {1} parameters:VERT_ALGORITHM {FILTERED}  } -vlnv altera.com:ip:intel_vvp_crs:24.10.0 vvp_crs_out
vds::create_cell -properties { parameters:BPS_IN {10} parameters:BPS_OUT {10} parameters:COEFFICIENT_INT_BITS {2} parameters:ENABLE_DEBUG {1} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL {4} parameters:REQ_FCOEFF_A0 {1.816} parameters:REQ_FCOEFF_A1 {-0.183} parameters:REQ_FCOEFF_B0 {1.0} parameters:REQ_FCOEFF_B2 {1.0} parameters:REQ_FCOEFF_C1 {-0.459} parameters:REQ_FCOEFF_C2 {1.54} parameters:REQ_FCOEFF_S0 {-929.792} parameters:REQ_FCOEFF_S1 {328.704} parameters:REQ_FCOEFF_S2 {-788.48} parameters:RUNTIME_CONTROL {1} parameters:SEPARATE_SLAVE_CLOCK {1} parameters:SUMMAND_INT_BITS {11} parameters:SUMMAND_SIGNED {1}  } -vlnv altera.com:ip:intel_vvp_csc:24.10.0 vvp_csc_in
vds::create_cell -properties { parameters:BPS_IN {10} parameters:BPS_OUT {10} parameters:COEFFICIENT_INT_BITS {2} parameters:ENABLE_DEBUG {1} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL {4} parameters:RUNTIME_CONTROL {1} parameters:SEPARATE_SLAVE_CLOCK {1} parameters:SUMMAND_INT_BITS {11} parameters:SUMMAND_SIGNED {1}  } -vlnv altera.com:ip:intel_vvp_csc:24.10.0 vvp_csc_out
vds::create_cell -properties { parameters:BPS {10} parameters:INPUT_MODE {INTERNAL} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:PIXELS_IN_PARALLEL {4}  } -vlnv altera.com:ip:intel_vvp_protocol_conv:24.11.0 vvp_full_to_lite
vds::create_cell -properties { parameters:BPS {10} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL {4}  } -vlnv altera.com:ip:intel_vvp_icon:99.0 vvp_icon
vds::create_cell -properties { parameters:BPS {10} parameters:CLIP_LONG_FIELDS {1} parameters:ENABLE_DEBUG {1} parameters:INPUT_MODE {EXTERNAL} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:OUTPUT_MODE {INTERNAL} parameters:PIXELS_IN_PARALLEL {4} parameters:RUNTIME_CONTROL {1} parameters:SEPARATE_SLAVE_CLOCK {1}  } -vlnv altera.com:ip:intel_vvp_protocol_conv:24.11.0 vvp_lite_to_full
vds::create_cell -properties { parameters:BLENDING_MODE_1 {1} parameters:BLENDING_MODE_2 {1} parameters:BPS {10} parameters:DO_ROUNDING {1} parameters:ENABLE_DEBUG {1} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:NUM_LAYERS {3} parameters:PIPELINE_LEVEL {3} parameters:PIXELS_IN_PARALLEL {4} parameters:RESTRICTED_OFFSETS_2 {1} parameters:SEPARATE_SLAVE_CLOCK {1}  } -vlnv altera.com:ip:intel_vvp_mixer:24.10.0 vvp_mixer
vds::create_cell -properties { parameters:BPS {10} parameters:DUAL_CLOCK {1} parameters:FIFO_DEPTH {512} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL_IN {2} parameters:PIXELS_IN_PARALLEL_OUT {8}  } -vlnv altera.com:ip:intel_vvp_pip_conv:24.10.0 vvp_pip_2_to_8
vds::create_cell -properties { parameters:BPS {10} parameters:DUAL_CLOCK {1} parameters:FIFO_DEPTH {512} parameters:NUMBER_OF_COLOR_PLANES {3} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL_IN {8} parameters:PIXELS_IN_PARALLEL_OUT {4}  } -vlnv altera.com:ip:intel_vvp_pip_conv:24.10.0 vvp_pip_8_to_4
vds::create_cell -properties { parameters:P_BPS {10} parameters:P_PIXELS_IN_PARALLEL {4}  } -vlnv altera.com:ip:intel_vvp_tmo:26.5.0 vvp_tmo
vds::create_cell -properties { parameters:BPS {10} parameters:CORE_PATTERN_0 {1} parameters:FIXED_HEIGHT {16384} parameters:FIXED_WIDTH {16384} parameters:PIPELINE_READY {1} parameters:PIXELS_IN_PARALLEL {4} parameters:RUNTIME_CONTROL {1} parameters:SEPARATE_SLAVE_CLOCK {1}  } -vlnv altera.com:ip:intel_vvp_tpg:24.10.0 vvp_tpg_base
vds::create_cell -properties { parameters:DEBUG_ENABLE {1} parameters:MAX_INPUT_WIDTH {7680} parameters:MAX_OUTPUT_WIDTH {7680} parameters:MEMORY_MAP {3} parameters:MIPMAP_ENABLE {1} parameters:NUM_ENGINES {4} parameters:PIXELS_IN_PARALLEL {4}  } -vlnv altera.com:ip:intel_vvp_warp:24.11.0 vvp_warp
vds::create_cell hps_subsys -type system -ref hps_subsys
vds::connect_interface_net -dest ddr4_dimm_emif|ctrl_amm_0 -src address_span_extender_warp_dimm|expanded_master
vds::assign_base_address -connection address_span_extender_warp_dimm.expanded_master/ddr4_dimm_emif.ctrl_amm_0 0x0000
vds::connect_interface_net -dest address_span_extender_warp_dimm|windowed_slave -src mm_pipeline_bridge|m0
vds::assign_base_address -connection mm_pipeline_bridge.m0/address_span_extender_warp_dimm.windowed_slave 0x0000
vds::connect_interface_net -dest ddr4_dimm_emif|emif_calbus -src ddr4_emif_cal|emif_calbus_0
vds::connect_interface_net -dest dr_f|host_reconfig_slave -src hdmi_phy_arbiter|dr_avmm_master
vds::assign_base_address -connection hdmi_phy_arbiter.dr_avmm_master/dr_f.host_reconfig_slave 0x0000
vds::connect_interface_net -dest hdmi_tx_phy|txphy_arbiter -src hdmi_phy_arbiter|txphy_arbiter
vds::connect_interface_net -dest hdmi_rx_phy|rxphy_arbiter -src hdmi_phy_arbiter|rxphy_arbiter
vds::connect_interface_net -dest hdmi_phy_arbiter|txphy_rcfg_slave -src hdmi_tx_phy|txphy_rcfg_master
vds::assign_base_address -connection hdmi_tx_phy.txphy_rcfg_master/hdmi_phy_arbiter.txphy_rcfg_slave 0x0000
vds::connect_interface_net -dest hdmi_phy_arbiter|rxphy_rcfg_slave -src hdmi_rx_phy|rxphy_rcfg_master
vds::assign_base_address -connection hdmi_rx_phy.rxphy_rcfg_master/hdmi_phy_arbiter.rxphy_rcfg_slave 0x0000
vds::connect_interface_net -dest hdmi_rx_bps_adapter|axi4s_vid_in -src hdmi_rx|axi4s_vid_out
vds::connect_interface_net -dest hdmi_rx|av_mm_control -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/hdmi_rx.av_mm_control 0x00080000
vds::connect_interface_net -dest hdmi_rx|audio_interface -src hdmi_tx|audio_interface
vds::connect_interface_net -dest hdmi_rx_phy|phy_interface -src hdmi_rx|phy_interface
vds::connect_interface_net -dest vvp_pip_8_to_4|axi4s_vid_in -src hdmi_rx_bps_adapter|axi4s_vid_out
vds::connect_interface_net -dest hdmi_rx_phy|av_mm_control -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/hdmi_rx_phy.av_mm_control 0x00021400
vds::connect_interface_net -dest hdmi_rx_phy|rx_phy_cdr_refclk_tmds -src systemclk_f|out_refclk_fgt_1
vds::connect_interface_net -dest hdmi_rx_phy|rx_phy_cdr_refclk_frl -src systemclk_f|out_refclk_fgt_0
vds::connect_interface_net -dest hdmi_rx_phy|systempll_clk -src systemclk_f|out_systempll_clk_0
vds::connect_interface_net -dest hdmi_tx|axi4s_vid_in -src hdmi_tx_bps_adapter|axi4s_vid_out
vds::connect_interface_net -dest hdmi_tx|av_mm_control -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/hdmi_tx.av_mm_control 0x00040000
vds::connect_interface_net -dest hdmi_tx_phy|phy_interface -src hdmi_tx|phy_interface
vds::connect_interface_net -dest hdmi_tx_bps_adapter|axi4s_vid_in -src vvp_pip_2_to_8|axi4s_vid_out
vds::connect_interface_net -dest hdmi_tx_phy|av_mm_control -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/hdmi_tx_phy.av_mm_control 0x00060000
vds::connect_interface_net -dest hdmi_tx_phy|tx_phy_refclk_tmds -src systemclk_f|out_refclk_fgt_2
vds::connect_interface_net -dest hdmi_tx_phy|tx_phy_refclk_frl -src systemclk_f|out_refclk_fgt_0
vds::connect_interface_net -dest hdmi_tx_phy|systempll_clk -src systemclk_f|out_systempll_clk_0
vds::connect_interface_net -dest hps_ftile_pio|s1 -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/hps_ftile_pio.s1 0x9240
vds::connect_interface_net -dest mm_pipeline_bridge|s0 -src vvp_warp|av_mm_memory_host
vds::assign_base_address -connection vvp_warp.av_mm_memory_host/mm_pipeline_bridge.s0 0x0000
vds::set_arbitration_priority 16 vvp_warp.av_mm_memory_host/mm_pipeline_bridge.s0
vds::connect_interface_net -dest mm_pipeline_bridge|s0 -src hps_subsys|hps_msgdma_mm_write
vds::assign_base_address -connection hps_subsys.hps_msgdma_mm_write/mm_pipeline_bridge.s0 0x0000
vds::connect_interface_net -dest redriver_i2c_master|csr -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/redriver_i2c_master.csr 0x9680
vds::connect_interface_net -dest tx_5v_pio_out|s1 -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/tx_5v_pio_out.s1 0x9640
vds::connect_interface_net -dest txclk_i2c_master|csr -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/txclk_i2c_master.csr 0x9600
vds::connect_interface_net -dest vvp_3d_lut|av_mm_cpu_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_3d_lut.av_mm_cpu_agent 0x00010000
vds::connect_interface_net -dest vvp_warp|axi4s_vid_in_0 -src vvp_3d_lut|axi4s_vid_out
vds::connect_interface_net -dest vvp_3d_lut|axi4s_vid_in -src vvp_tmo|axi4s_vid_out
vds::connect_interface_net -dest vvp_csc_in|axi4s_vid_in -src vvp_crs_in|axi4s_vid_out
vds::connect_interface_net -dest vvp_crs_in|axi4s_vid_in -src vvp_pip_8_to_4|axi4s_vid_out
vds::connect_interface_net -dest vvp_crs_out|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_crs_out.av_mm_control_agent 0x9000
vds::connect_interface_net -dest vvp_pip_2_to_8|axi4s_vid_in -src vvp_crs_out|axi4s_vid_out
vds::connect_interface_net -dest vvp_crs_out|axi4s_vid_in -src vvp_csc_out|axi4s_vid_out
vds::connect_interface_net -dest vvp_csc_in|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_csc_in.av_mm_control_agent 0x8c00
vds::connect_interface_net -dest vvp_full_to_lite|axi4s_vid_in -src vvp_csc_in|axi4s_vid_out
vds::connect_interface_net -dest vvp_csc_out|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_csc_out.av_mm_control_agent 0x8e00
vds::connect_interface_net -dest vvp_csc_out|axi4s_vid_in -src vvp_mixer|axi4s_vid_out
vds::connect_interface_net -dest vvp_tmo|axi4s_vid_in -src vvp_full_to_lite|axi4s_vid_out
vds::connect_interface_net -dest vvp_mixer|axi4s_vid_2_in -src vvp_icon|axi4s_vid_out
vds::connect_interface_net -dest vvp_lite_to_full|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_lite_to_full.av_mm_control_agent 0x8a00
vds::connect_interface_net -dest vvp_mixer|axi4s_vid_1_in -src vvp_lite_to_full|axi4s_vid_out
vds::connect_interface_net -dest vvp_lite_to_full|axi4s_vid_in -src vvp_warp|axi4s_vid_out_0
vds::connect_interface_net -dest vvp_mixer|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_mixer.av_mm_control_agent 0x8000
vds::connect_interface_net -dest vvp_mixer|axi4s_vid_0_in -src vvp_tpg_base|axi4s_vid_out
vds::connect_interface_net -dest vvp_tmo|av_mm_cpu_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_tmo.av_mm_cpu_agent 0x8400
vds::connect_interface_net -dest vvp_tpg_base|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_tpg_base.av_mm_control_agent 0x8800
vds::connect_interface_net -dest vvp_warp|av_mm_control_agent -src hps_subsys|hps_mm_bridge_m0
vds::assign_base_address -connection hps_subsys.hps_mm_bridge_m0/vvp_warp.av_mm_control_agent 0x0000
vds::export_interface_pin hps_subsys|hps_io hps_io
vds::export_interface_pin hps_subsys|intel_agilex_hps_h2f_cs hps_h2f_cs
vds::export_interface_pin hps_subsys|emif_hps_mem hps_emif_mem
vds::export_interface_pin txclk_i2c_master|i2c_serial txclk_i2c_master
vds::export_interface_pin systemclk_f|refclk_fgt systemclk_f_refclk_fgt
vds::export_interface_pin redriver_i2c_master|i2c_serial redriver_i2c_master
vds::export_interface_pin hdmi_tx_phy|tx_tmds_freq hdmi_tx_phy_tx_tmds_freq
vds::export_interface_pin hdmi_tx_phy|tx_serial_data hdmi_tx_phy_tx_serial_data
vds::export_interface_pin hdmi_tx|i2c_interface hdmi_tx_i2c_interface
vds::export_interface_pin hdmi_rx_phy|hpd_interface hdmi_rx_phy_hpd_interface
vds::export_interface_pin hdmi_rx_phy|rx_tmds_freq hdmi_rx_phy_rx_tmds_freq
vds::export_interface_pin hdmi_rx_phy|rx_serial_data hdmi_rx_phy_rx_serial_data
vds::export_interface_pin hdmi_rx|av_mm_aux_out hdmi_rx_av_mm_aux_out
vds::export_interface_pin hdmi_rx|i2c_interface hdmi_rx_i2c_interface
vds::export_interface_pin hdmi_rx|hpd_interface hdmi_rx_hpd_interface
vds::export_interface_pin ddr4_dimm_emif|status ddr4_dimm_emif_status
vds::export_interface_pin ddr4_dimm_emif|mem ddr4_dimm_emif_mem
vds::connect_net -src axis_clock_pll|locked -dest sys_rst|pll_locked_in_0
vds::connect_net -src axis_clock_pll|outclk0 -dest hdmi_rx|axi4s_clk
vds::connect_net -src axis_clock_pll|outclk0 -dest hdmi_tx|axi4s_clk
vds::connect_net -src axis_clock_pll|outclk0 -dest vvp_pip_8_to_4|in_clock
vds::connect_net -src axis_clock_pll|outclk0 -dest hdmi_rx_phy|in_vid_clk
vds::connect_net -src axis_clock_pll|outclk0 -dest vvp_tmo|internal_cpu_clock
vds::connect_net -src axis_clock_pll|outclk0 -dest hdmi_rx_bps_adapter|main_clock
vds::connect_net -src axis_clock_pll|outclk0 -dest hdmi_tx_bps_adapter|main_clock
vds::connect_net -src axis_clock_pll|outclk0 -dest vvp_pip_2_to_8|out_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_warp|axi4s_vid_in_0_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_warp|axi4s_vid_out_0_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_warp|core_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_pip_2_to_8|in_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_crs_in|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_crs_out|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_csc_in|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_csc_out|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_full_to_lite|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_icon|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_lite_to_full|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_mixer|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_tpg_base|main_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_pip_8_to_4|out_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_3d_lut|vid_clock
vds::connect_net -src axis_clock_pll|outclk1 -dest vvp_tmo|vid_clock
vds::connect_net -src ddr4_dimm_emif|emif_usr_clk -dest vvp_warp|av_mm_memory_host_clock
vds::connect_net -src ddr4_dimm_emif|emif_usr_clk -dest mm_pipeline_bridge|clk
vds::connect_net -src ddr4_dimm_emif|emif_usr_clk -dest address_span_extender_warp_dimm|clock
vds::connect_net -src ddr4_dimm_emif|emif_usr_clk -dest hps_subsys|fpga_axi_clk_bridge_in_clk
vds::connect_net -src ddr4_dimm_emif|emif_usr_reset_n -dest vvp_warp|av_mm_memory_host_reset
vds::connect_net -src ddr4_dimm_emif|emif_usr_reset_n -dest hps_subsys|fpga_axi_rst_bridge_in_rst
vds::connect_net -src ddr4_dimm_emif|emif_usr_reset_n -dest address_span_extender_warp_dimm|reset
vds::connect_net -src ddr4_dimm_emif|emif_usr_reset_n -dest mm_pipeline_bridge|reset
vds::export_pin ddr4_dimm_emif|local_reset_status ddr4_dimm_emif_local_reset_status
vds::export_pin ddr4_dimm_emif|local_reset_req ddr4_dimm_emif_local_reset_req
vds::export_pin ddr4_dimm_emif|oct ddr4_dimm_emif_oct
vds::export_pin ddr4_dimm_emif|pll_ref_clk ddr4_dimm_emif_pll_ref_clk
vds::connect_net -src ddr4_emif_cal|emif_calbus_clk -dest ddr4_dimm_emif|emif_calbus_clk
vds::connect_net -src dr_f|i_dr_new_cfg_applied_ack -dest hdmi_phy_arbiter|o_dr_new_cfg_applied_ack
vds::export_pin dr_f|o_dr_curr_profile_id dr_f_o_dr_curr_profile_id
vds::export_pin dr_f|o_dr_error_status dr_f_o_dr_error_status
vds::export_pin dr_f|o_dr_in_progress dr_f_o_dr_in_progress
vds::connect_net -src dr_f|o_dr_new_cfg_applied -dest hdmi_phy_arbiter|i_dr_new_cfg_applied
vds::export_pin dr_f|i_rst_n dr_f_i_rst_n
vds::connect_net -src hdmi_rx_phy|pll_vid_clk_locked -dest sys_rst|pll_locked_out_0
vds::export_pin hdmi_rx_phy|device_ready hdmi_rx_phy_device_ready
vds::export_pin hdmi_tx|audio_mute hdmi_tx_audio_mute
vds::export_pin hdmi_tx|hpd_interface hdmi_tx_hpd_interface
vds::export_pin hdmi_tx_phy|device_ready hdmi_tx_phy_device_ready
vds::export_pin hdmi_tx_phy|in_vid_clk hdmi_tx_phy_in_vid_clk
vds::export_pin hps_subsys|emif_hps_oct hps_emif_oct
vds::export_pin hps_subsys|emif_hps_pll_ref_clk hps_emif_pll_ref_clk
vds::export_pin hps_subsys|intel_agilex_hps_f2h_stm_hw_events hps_f2h_stm_hw_events
vds::export_pin hps_ftile_pio|external_connection hps_ftile_pio
vds::export_pin hps_subsys|h2f_reset hps_h2f_reset
vds::export_pin hps_subsys|wd_reset hps_wd_reset
vds::connect_net -src phy_rst_sync|reset_out -dest hdmi_rx_phy|reset
vds::connect_net -src phy_rst_sync|reset_out -dest hdmi_tx_phy|reset
vds::export_pin phy_rst_sync|reset_in0 phy_rst_sync_reset_in0
vds::export_pin phy_rst_sync|reset_in1 phy_rst_sync_reset_in1
vds::connect_net -src pll_rst|reset_out -dest axis_clock_pll|reset
vds::export_pin pll_rst|reset_in0 pll_rst_reset_in0
vds::connect_net -src sys_clk|out_clk -dest vvp_crs_out|agent_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_csc_in|agent_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_csc_out|agent_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_lite_to_full|agent_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_mixer|agent_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_tpg_base|agent_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_warp|av_mm_control_agent_clock
vds::connect_net -src sys_clk|out_clk -dest hdmi_phy_arbiter|clk
vds::connect_net -src sys_clk|out_clk -dest hps_ftile_pio|clk
vds::connect_net -src sys_clk|out_clk -dest phy_rst_sync|clk
vds::connect_net -src sys_clk|out_clk -dest pll_rst|clk
vds::connect_net -src sys_clk|out_clk -dest sys_rst|clk
vds::connect_net -src sys_clk|out_clk -dest tx_5v_pio_out|clk
vds::connect_net -src sys_clk|out_clk -dest redriver_i2c_master|clock
vds::connect_net -src sys_clk|out_clk -dest systemclk_f|clock
vds::connect_net -src sys_clk|out_clk -dest txclk_i2c_master|clock
vds::connect_net -src sys_clk|out_clk -dest vvp_3d_lut|cpu_clock
vds::connect_net -src sys_clk|out_clk -dest vvp_tmo|external_cpu_clock
vds::connect_net -src sys_clk|out_clk -dest hps_subsys|hps_axi_clk_bridge_in_clk
vds::connect_net -src sys_clk|out_clk -dest hdmi_rx|i2c_clk
vds::connect_net -src sys_clk|out_clk -dest hdmi_rx_phy|i2c_clk
vds::connect_net -src sys_clk|out_clk -dest dr_f|i_cpu_clk
vds::connect_net -src sys_clk|out_clk -dest dr_f|i_csr_clk
vds::connect_net -src sys_clk|out_clk -dest hdmi_rx|mgmt_clk
vds::connect_net -src sys_clk|out_clk -dest hdmi_rx_phy|mgmt_clk
vds::connect_net -src sys_clk|out_clk -dest hdmi_tx|mgmt_clk
vds::connect_net -src sys_clk|out_clk -dest hdmi_tx_phy|mgmt_clk
vds::connect_net -src sys_clk|out_clk -dest axis_clock_pll|refclk
vds::export_pin sys_clk|in_clk sys_clk_in_clk
vds::connect_net -src sys_rst|out_reset -dest vvp_crs_out|agent_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_csc_in|agent_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_csc_out|agent_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_lite_to_full|agent_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_mixer|agent_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_tpg_base|agent_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_warp|av_mm_control_agent_reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_rx|axi4s_reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_tx|axi4s_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_warp|axi4s_vid_in_0_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_warp|axi4s_vid_out_0_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_warp|core_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_3d_lut|cpu_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_tmo|external_cpu_reset
vds::connect_net -src sys_rst|out_reset -dest hps_subsys|hps_axi_rst_bridge_in_rst
vds::connect_net -src sys_rst|out_reset -dest vvp_pip_2_to_8|in_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_pip_8_to_4|in_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_tmo|internal_cpu_reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_rx_bps_adapter|main_reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_tx_bps_adapter|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_crs_in|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_crs_out|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_csc_in|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_csc_out|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_full_to_lite|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_icon|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_lite_to_full|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_mixer|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_tpg_base|main_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_pip_2_to_8|out_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_pip_8_to_4|out_reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_phy_arbiter|reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_rx|reset
vds::connect_net -src sys_rst|out_reset -dest hdmi_tx|reset
vds::connect_net -src sys_rst|out_reset -dest hps_ftile_pio|reset
vds::connect_net -src sys_rst|out_reset -dest systemclk_f|reset
vds::connect_net -src sys_rst|out_reset -dest tx_5v_pio_out|reset
vds::connect_net -src sys_rst|out_reset -dest redriver_i2c_master|reset_sink
vds::connect_net -src sys_rst|out_reset -dest txclk_i2c_master|reset_sink
vds::connect_net -src sys_rst|out_reset -dest vvp_3d_lut|vid_reset
vds::connect_net -src sys_rst|out_reset -dest vvp_tmo|vid_reset
vds::export_pin sys_rst|in_reset_0 sys_rst_in_reset
vds::connect_net -src systemclk_f|out_coreclk_1 -dest hdmi_rx_phy|rx_tmds_clk
vds::connect_net -src systemclk_f|out_coreclk_2 -dest hdmi_tx_phy|tx_tmds_clk
vds::export_pin systemclk_f|out_systempll_synthlock_0 systemclk_f_out_systempll_synthlock_0
vds::export_pin systemclk_f|refclk_fgt_enabled_1 systemclk_f_refclk_fgt_enabled_1
vds::export_pin systemclk_f|refclk_fgt_enabled_2 systemclk_f_refclk_fgt_enabled_2
vds::export_pin systemclk_f|disable_refclk_monitor_0 systemclk_f_disable_refclk_monitor_0
vds::export_pin systemclk_f|disable_refclk_monitor_1 systemclk_f_disable_refclk_monitor_1
vds::export_pin systemclk_f|disable_refclk_monitor_2 systemclk_f_disable_refclk_monitor_2
vds::export_pin systemclk_f|en_refclk_fgt_0 systemclk_f_en_refclk_fgt_0
vds::export_pin systemclk_f|en_refclk_fgt_1 systemclk_f_en_refclk_fgt_1
vds::export_pin systemclk_f|en_refclk_fgt_2 systemclk_f_en_refclk_fgt_2
vds::export_pin systemclk_f|refclock_ready systemclk_f_refclock_ready
vds::export_pin tx_5v_pio_out|external_connection tx_5v_pio_out
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } address_span_extender_warp_dimm.expanded_master
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } hdmi_phy_arbiter.dr_avmm_master
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } hdmi_rx_phy.rxphy_rcfg_master
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } hdmi_tx_phy.txphy_rcfg_master
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 4 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } hps_subsys.hps_mm_bridge_m0
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } mm_pipeline_bridge.m0
vds::set_domain_properties {qsys_mm.burstAdapterImplementation GENERIC_CONVERTER qsys_mm.clockCrossingAdapter HANDSHAKE qsys_mm.enableAllPipelines FALSE qsys_mm.enableEccProtection FALSE qsys_mm.enableInstrumentation FALSE qsys_mm.enableOutOfOrderSupport FALSE qsys_mm.fifoDepth 8 qsys_mm.insertDefaultSlave FALSE qsys_mm.interconnectResetSource DEFAULT qsys_mm.maxAdditionalLatency 1 qsys_mm.optimizeRdFifoSize FALSE qsys_mm.piplineType PIPELINE_STAGE qsys_mm.responseFifoType REGISTER_BASED qsys_mm.splitCommandsFor4KBoundary FALSE qsys_mm.syncResets TRUE qsys_mm.widthAdapterImplementation GENERIC_CONVERTER } vvp_warp.av_mm_memory_host
vds::validate_system
vds::save_system wt3_pipeline
