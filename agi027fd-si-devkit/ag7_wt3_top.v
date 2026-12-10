// (C) 2001-2025 Altera Corporation. All rights reserved.
// Your use of Altera Corporation's design tools, logic functions and other 
// software and tools, and its AMPP partner logic functions, and any output 
// files from any of the foregoing (including device programming or simulation 
// files), and any associated documentation or information are expressly subject 
// to the terms and conditions of the Altera Program License Subscription 
// Agreement, Altera IP License Agreement, or other applicable 
// license agreement, including, without limitation, that your use is for the 
// sole purpose of programming logic devices manufactured by Altera and sold by 
// Altera or its authorized distributors.  Please refer to the applicable 
// agreement for further details.

module ag7_wt3_top (
  //Clocks Inputs  
  input         core_refclk_100,     //Si5332 out_6
  input         fgt_refclk_frl,      //Si5339 out_9
  input         fgt_refclk_tmds_rx,  //HDMI RX FMC
  input         fgt_refclk_tmds_tx,  //Si5339 out_5
  input         core_vidclk_tx,      //Si5339 out_6

  //FPGA Mezzanine Card (fmcb)
  //XCVR Interface
  input  [3:0]  fmc_rx_p,            //rxphy_serial_data
  input  [3:0]  fmc_rx_n,            //rxphy_serial_data

  output [3:0]  fmc_tx_p,            //txphy_serial_data
  output [3:0]  fmc_tx_n,            //txphy_serial_data   

  inout         hdmi_tx_ti_i2c_sda,  
  inout         hdmi_tx_ti_i2c_scl,  
  input         hdmi_5v_detect_n,    
  
  output        hdmi_rx_hpd,         
  inout         hdmi_rx_i2c_sda,     
  input         hdmi_rx_i2c_scl,     

  output        hdmi_tx_5v,
  input         hdmi_tx_hpd_n,       
  inout         hdmi_tx_i2c_sda,     
  inout         hdmi_tx_i2c_scl,     

  // Si5391 I2C
  inout         hdmi_txclk_i2c_scl,
  inout         hdmi_txclk_i2c_sda,

  //DDR4 DIMM WT3 Pipeline
  input  wire              ddr4_dimm_ref_clk, 
  input  wire              ddr4_dimm_rzq,     
  output wire [0:0]        ddr4_dimm_ck,      
  output wire [0:0]        ddr4_dimm_ck_n,    
  output wire [16:0]       ddr4_dimm_a,       
  output wire [0:0]        ddr4_dimm_act_n,   
  output wire [1:0]        ddr4_dimm_ba,      
  output wire [1:0]        ddr4_dimm_bg,      
  output wire [0:0]        ddr4_dimm_cke,     
  output wire [0:0]        ddr4_dimm_cs_n,    
  output wire [0:0]        ddr4_dimm_odt,     
  output wire [0:0]        ddr4_dimm_reset_n, 
  output wire [0:0]        ddr4_dimm_par,     
  input  wire [0:0]        ddr4_dimm_altert_n,
  inout  wire [17:0]       ddr4_dimm_dqs,     
  inout  wire [17:0]       ddr4_dimm_dqs_n,   
  inout  wire [71:0]       ddr4_dimm_dq,      

  //HPS IO48
  input    wire            hps_jtag_tck,
  input    wire            hps_jtag_tms,
  output   wire            hps_jtag_tdo,
  input    wire            hps_jtag_tdi,
  output   wire            hps_sdmmc_CCLK, 
  inout    wire            hps_sdmmc_CMD,          
  inout    wire            hps_sdmmc_D0,          
  inout    wire            hps_sdmmc_D1,          
  inout    wire            hps_sdmmc_D2,        
  inout    wire            hps_sdmmc_D3,        
  inout    wire            hps_usb0_DATA0,         
  inout    wire            hps_usb0_DATA1,      
  inout    wire            hps_usb0_DATA2,        
  inout    wire            hps_usb0_DATA3,       
  inout    wire            hps_usb0_DATA4,        
  inout    wire            hps_usb0_DATA5,      
  inout    wire            hps_usb0_DATA6,      
  inout    wire            hps_usb0_DATA7,         
  input    wire            hps_usb0_CLK,         
  output   wire            hps_usb0_STP,       
  input    wire            hps_usb0_DIR,        
  input    wire            hps_usb0_NXT, 
  output   wire            hps_emac0_TX_CLK,
  input    wire            hps_emac0_RX_CLK,      
  output   wire            hps_emac0_TX_CTL,
  input    wire            hps_emac0_RX_CTL,      
  output   wire            hps_emac0_TXD0,       
  output   wire            hps_emac0_TXD1,
  input    wire            hps_emac0_RXD0,     
  input    wire            hps_emac0_RXD1,                
  output   wire            hps_emac0_TXD2,        
  output   wire            hps_emac0_TXD3,
  input    wire            hps_emac0_RXD2,        
  input    wire            hps_emac0_RXD3, 
  inout    wire            hps_emac0_MDIO,         
  output   wire            hps_emac0_MDC,
  input    wire            hps_uart0_RX,       
  output   wire            hps_uart0_TX, 
  inout    wire            hps_i2c1_SDA,        
  inout    wire            hps_i2c1_SCL, 
  inout    wire            hps_gpio1_io0,
  inout    wire            hps_gpio1_io1,
  inout    wire            hps_gpio1_io4,
  inout    wire            hps_gpio1_io5,
  inout    wire            hps_gpio1_io19,
  inout    wire            hps_gpio1_io20,
  inout    wire            hps_gpio1_io21,
  input    wire            hps_ref_clk,

  // HPS EMIF
  output   wire [0:0]      hps_emif_mem_mem_ck,
  output   wire [0:0]      hps_emif_mem_mem_ck_n,
  output   wire [16:0]     hps_emif_mem_mem_a,
  output   wire [0:0]      hps_emif_mem_mem_act_n,
  output   wire [1:0]      hps_emif_mem_mem_ba,
  output   wire [1-1:0]    hps_emif_mem_mem_bg,
  output   wire [0:0]      hps_emif_mem_mem_cke,
  output   wire [0:0]      hps_emif_mem_mem_cs_n,
  output   wire [0:0]      hps_emif_mem_mem_odt,
  output   wire [0:0]      hps_emif_mem_mem_reset_n,
  output   wire [0:0]      hps_emif_mem_mem_par,
  input    wire [0:0]      hps_emif_mem_mem_alert_n,
  input    wire            hps_emif_oct_oct_rzqin,
  input    wire            hps_emif_pll_ref_clk,
  inout    wire [8-1:0]    hps_emif_mem_mem_dbi_n,
  inout    wire [64-1:0]   hps_emif_mem_mem_dq,
  inout    wire [8-1:0]    hps_emif_mem_mem_dqs,
  inout    wire [8-1:0]    hps_emif_mem_mem_dqs_n,
  
  //SGPIO
  input         fpga_sgpio_clk,
  input         fpga_sgpio_sync,
  input         fpga_sgpi,
  output        fpga_sgpo  //user_led
);

wire            device_ready;

// Redriver I2C interface
wire            redriver_i2c_sda_in;
wire            redriver_i2c_scl_in;
wire            redriver_i2c_sda_oe;
wire            redriver_i2c_scl_oe;

// TX clock I2C interface
wire            txclk_i2c_master_sda_in;
wire            txclk_i2c_master_scl_in;
wire            txclk_i2c_master_sda_oe;
wire            txclk_i2c_master_scl_oe;

wire            rx_5v_detect;
wire            rx_hpd_req;

wire [2:0]      systemclk_f_refclock_ready;

wire            sgpio_reset_sync;	
wire  [7:0]     user_led;
wire  [7:0]     user_led_pio;
wire            ddr_cal_fail;

//HPS signals
wire [43:0]     stm_hw_events;
wire [7:0]      hps_ftile_pio;
wire            fgt_enable;


//========================================================================//
// Device initialization using reset release IP
//========================================================================//
wire device_not_ready;
assign device_ready = ~device_not_ready;

reset_release reset_release_inst (
  .ninit_done (device_not_ready)
);

//========================================================================//
// F-tile clocks are ready
//========================================================================//
assign      fgt_enable = hps_ftile_pio[0];
assign      systemclk_f_refclock_ready = {3{fgt_enable}};

//-------------------------------------------------------------------------------
// SGPIO slave for User LED and DIPSW
//-------------------------------------------------------------------------------
assign user_led_pio = {~ddr_cal_fail, 7'b1}; //8 User LEDs, 1'b0 == LED on.

altera_reset_controller #(
  .NUM_RESET_INPUTS          (1),
  .RESET_REQ_WAIT_TIME       (1),
  .MIN_RST_ASSERTION_TIME    (3),
  .RESET_REQ_EARLY_DSRT_TIME (1)
) sgpio_reset_sync_inst (
  .reset_in0      (device_not_ready),
  .clk            (fpga_sgpio_clk),
  .reset_out      (sgpio_reset_sync)
);

altera_std_synchronizer_bundle #(
  .width      (8),
  .depth      (3)
) user_led_sync_inst (
  .clk        (fpga_sgpio_clk), 
  .reset_n    (~sgpio_reset_sync),
  .din        (user_led_pio),
  .dout       (user_led)
);

sgpio_slave sgpio_slave_inst (
  .i_rstn             (~sgpio_reset_sync),
  .i_user_led         (user_led),
  .o_user_sw          (),
  .o_user_sw_valid    (),

  .i_clk              (fpga_sgpio_clk),
  .i_sync             (fpga_sgpio_sync),
  .i_mosi             (fpga_sgpi),
  .o_miso             (fpga_sgpo)
);

//---------------------------------------------------------------------------
// GPIO IP for I2C Masters
//---------------------------------------------------------------------------
output_buf_i2c u_ti_scl_buf (
  .datain   ( 1'b0                    ),
  .padio    ( hdmi_tx_ti_i2c_scl      ), 
  .oe       ( redriver_i2c_scl_oe     ),
  .dataout  ( redriver_i2c_scl_in     )
);

output_buf_i2c u_ti_sda_buf (
  .datain   ( 1'b0                    ),
  .padio    ( hdmi_tx_ti_i2c_sda      ), 
  .oe       ( redriver_i2c_sda_oe     ),
  .dataout  ( redriver_i2c_sda_in     )
);

assign stm_hw_events = 44'b0;

wt3_pipeline u_wt3_pipeline (
  .sys_clk_in_clk_clk                                            (core_refclk_100),
	.sys_rst_in_reset_reset                                        (device_not_ready),
  .pll_rst_reset_in0_reset                                       (device_not_ready),
  .phy_rst_sync_reset_in0_reset                                  (device_not_ready),
  .phy_rst_sync_reset_in1_reset                                  (~fgt_enable),
		
	.txclk_i2c_master_sda_in                                       (txclk_i2c_master_sda_in),
	.txclk_i2c_master_scl_in                                       (txclk_i2c_master_scl_in),
	.txclk_i2c_master_sda_oe                                       (txclk_i2c_master_sda_oe),
	.txclk_i2c_master_scl_oe                                       (txclk_i2c_master_scl_oe),

  .redriver_i2c_master_sda_in                                    (redriver_i2c_sda_in),
	.redriver_i2c_master_scl_in                                    (redriver_i2c_scl_in),
	.redriver_i2c_master_sda_oe                                    (redriver_i2c_sda_oe),
	.redriver_i2c_master_scl_oe                                    (redriver_i2c_scl_oe),
		
	.dr_f_i_rst_n_reset_n                                          (device_ready),
	.dr_f_o_dr_curr_profile_id_o_dr_curr_profile_id                (),
	.dr_f_o_dr_in_progress_o_dr_in_progress                        (),
	.dr_f_o_dr_error_status_o_dr_error_status                      (),
		
	.hdmi_rx_hpd_interface_in_5v_power                             (rx_5v_detect),
	.hdmi_rx_hpd_interface_hpd                                     (hdmi_rx_hpd),
	.hdmi_rx_i2c_interface_scl                                     (hdmi_rx_i2c_scl),
	.hdmi_rx_i2c_interface_sda                                     (hdmi_rx_i2c_sda),
	.hdmi_rx_av_mm_aux_out_aux_pkt_data                            (),
	.hdmi_rx_av_mm_aux_out_aux_pkt_addr                            (),
	.hdmi_rx_av_mm_aux_out_aux_pkt_wr                              (),
		
  .hdmi_rx_phy_rx_serial_data_wire1                              (fmc_rx_p),
	.hdmi_rx_phy_rx_serial_data_wire2                              (fmc_rx_n),
	.hdmi_rx_phy_rx_tmds_freq_tmds_freq                            (),
	.hdmi_rx_phy_rx_tmds_freq_tmds_freq_valid                      (),
	.hdmi_rx_phy_device_ready_device_ready                         (device_ready),
	.hdmi_rx_phy_hpd_interface_hdmi_5v_detect                      ({~hdmi_5v_detect_n}),
	.hdmi_rx_phy_hpd_interface_rx_5v_detect                        (rx_5v_detect),
		
  .hdmi_tx_hpd_interface_hpd                                     (~hdmi_tx_hpd_n),
	.hdmi_tx_i2c_interface_sda                                     (hdmi_tx_i2c_sda),
	.hdmi_tx_i2c_interface_scl                                     (hdmi_tx_i2c_scl),
	.hdmi_tx_audio_mute_audio_mute                                 (1'b0),
  .tx_5v_pio_out_export                                          (hdmi_tx_5v),
  .hps_ftile_pio_export                                          (hps_ftile_pio),
		
  .hdmi_tx_phy_tx_serial_data_wire1                              (fmc_tx_p),
	.hdmi_tx_phy_tx_serial_data_wire2                              (fmc_tx_n),
	.hdmi_tx_phy_in_vid_clk_clk                                    (core_vidclk_tx),
	.hdmi_tx_phy_device_ready_device_ready                         (device_ready),
	.hdmi_tx_phy_tx_tmds_freq_tmds_freq                            (),
	.hdmi_tx_phy_tx_tmds_freq_tmds_freq_valid                      (),
    
  .systemclk_f_out_systempll_synthlock_0_out_systempll_synthlock (),
	.systemclk_f_refclk_fgt_in_refclk_fgt_0                        (fgt_refclk_frl),
	.systemclk_f_refclk_fgt_in_refclk_fgt_1                        (fgt_refclk_tmds_rx),
	.systemclk_f_refclk_fgt_in_refclk_fgt_2                        (fgt_refclk_tmds_tx),
  .systemclk_f_refclock_ready_refclock_ready                     (systemclk_f_refclock_ready),
  .systemclk_f_en_refclk_fgt_0_en_refclk_fgt_0                   (fgt_enable),
	.systemclk_f_en_refclk_fgt_1_en_refclk_fgt_1                   (hdmi_rx_hpd),
	.systemclk_f_en_refclk_fgt_2_en_refclk_fgt_2                   (1'b1),
	.systemclk_f_disable_refclk_monitor_0_disable_refclk_monitor_0 (1'b0),
	.systemclk_f_disable_refclk_monitor_1_disable_refclk_monitor_1 (1'b1),
	.systemclk_f_disable_refclk_monitor_2_disable_refclk_monitor_2 (1'b1),
	.systemclk_f_refclk_fgt_enabled_1_refclk_fgt_enabled_1         (),
	.systemclk_f_refclk_fgt_enabled_2_refclk_fgt_enabled_2         (),

  // DDR4 DIMM
  .ddr4_dimm_emif_local_reset_req_local_reset_req                (device_not_ready),
	.ddr4_dimm_emif_local_reset_status_local_reset_done            (),
	.ddr4_dimm_emif_pll_ref_clk_clk                                (ddr4_dimm_ref_clk),
	.ddr4_dimm_emif_oct_oct_rzqin                                  (ddr4_dimm_rzq),
	.ddr4_dimm_emif_mem_mem_ck                                     (ddr4_dimm_ck),
	.ddr4_dimm_emif_mem_mem_ck_n                                   (ddr4_dimm_ck_n),
	.ddr4_dimm_emif_mem_mem_a                                      (ddr4_dimm_a),
	.ddr4_dimm_emif_mem_mem_act_n                                  (ddr4_dimm_act_n),
	.ddr4_dimm_emif_mem_mem_ba                                     (ddr4_dimm_ba),
	.ddr4_dimm_emif_mem_mem_bg                                     (ddr4_dimm_bg),
	.ddr4_dimm_emif_mem_mem_cke                                    (ddr4_dimm_cke),
	.ddr4_dimm_emif_mem_mem_cs_n                                   (ddr4_dimm_cs_n),
	.ddr4_dimm_emif_mem_mem_odt                                    (ddr4_dimm_odt),
	.ddr4_dimm_emif_mem_mem_reset_n                                (ddr4_dimm_reset_n),
	.ddr4_dimm_emif_mem_mem_par                                    (ddr4_dimm_par),
	.ddr4_dimm_emif_mem_mem_alert_n                                (ddr4_dimm_altert_n),
	.ddr4_dimm_emif_mem_mem_dqs                                    (ddr4_dimm_dqs),
	.ddr4_dimm_emif_mem_mem_dqs_n                                  (ddr4_dimm_dqs_n),
	.ddr4_dimm_emif_mem_mem_dq                                     (ddr4_dimm_dq),
	.ddr4_dimm_emif_status_local_cal_success                       (),
	.ddr4_dimm_emif_status_local_cal_fail                          (ddr_cal_fail),

  // HPS IO
  .hps_wd_reset_reset_n                                          (),
	.hps_f2h_stm_hw_events_stm_hwevents                            (stm_hw_events),
	.hps_h2f_cs_ntrst                                              (1'b1),
	.hps_h2f_cs_tck                                                (1'b1),
	.hps_h2f_cs_tdi                                                (1'b1),
	.hps_h2f_cs_tdo                                                (),
	.hps_h2f_cs_tdoen                                              (),
	.hps_h2f_cs_tms                                                (1'b1),

  .hps_io_hps_osc_clk                                            (hps_ref_clk),
  .hps_io_jtag_tck                                               (hps_jtag_tck),
  .hps_io_jtag_tms                                               (hps_jtag_tms),
  .hps_io_jtag_tdo                                               (hps_jtag_tdo),
  .hps_io_jtag_tdi                                               (hps_jtag_tdi),
  .hps_io_EMAC0_TX_CLK                                           (hps_emac0_TX_CLK),
  .hps_io_EMAC0_RX_CLK                                           (hps_emac0_RX_CLK),
  .hps_io_EMAC0_TX_CTL                                           (hps_emac0_TX_CTL),
  .hps_io_EMAC0_RX_CTL                                           (hps_emac0_RX_CTL),
  .hps_io_EMAC0_TXD0                                             (hps_emac0_TXD0),
  .hps_io_EMAC0_TXD1                                             (hps_emac0_TXD1),
  .hps_io_EMAC0_RXD0                                             (hps_emac0_RXD0),
  .hps_io_EMAC0_RXD1                                             (hps_emac0_RXD1),
  .hps_io_EMAC0_TXD2                                             (hps_emac0_TXD2),
  .hps_io_EMAC0_TXD3                                             (hps_emac0_TXD3),
  .hps_io_EMAC0_RXD2                                             (hps_emac0_RXD2),
  .hps_io_EMAC0_RXD3                                             (hps_emac0_RXD3),
  .hps_io_EMAC0_MDIO                                             (hps_emac0_MDIO),
  .hps_io_EMAC0_MDC                                              (hps_emac0_MDC),
  .hps_io_SDMMC_CCLK                                             (hps_sdmmc_CCLK),
  .hps_io_SDMMC_CMD                                              (hps_sdmmc_CMD),
  .hps_io_SDMMC_D0                                               (hps_sdmmc_D0),
  .hps_io_SDMMC_D1                                               (hps_sdmmc_D1),
  .hps_io_SDMMC_D2                                               (hps_sdmmc_D2),
  .hps_io_SDMMC_D3                                               (hps_sdmmc_D3),
  .hps_io_I2C1_SDA                                               (hps_i2c1_SDA),
  .hps_io_I2C1_SCL                                               (hps_i2c1_SCL),
  .hps_io_UART0_RX                                               (hps_uart0_RX),
  .hps_io_UART0_TX                                               (hps_uart0_TX),
  .hps_io_USB0_CLK                                               (hps_usb0_CLK),
  .hps_io_USB0_STP                                               (hps_usb0_STP),
  .hps_io_USB0_DIR                                               (hps_usb0_DIR),
  .hps_io_USB0_NXT                                               (hps_usb0_NXT),
  .hps_io_USB0_DATA0                                             (hps_usb0_DATA0),
  .hps_io_USB0_DATA1                                             (hps_usb0_DATA1),
  .hps_io_USB0_DATA2                                             (hps_usb0_DATA2),
  .hps_io_USB0_DATA3                                             (hps_usb0_DATA3),
  .hps_io_USB0_DATA4                                             (hps_usb0_DATA4),
  .hps_io_USB0_DATA5                                             (hps_usb0_DATA5),
  .hps_io_USB0_DATA6                                             (hps_usb0_DATA6),
  .hps_io_USB0_DATA7                                             (hps_usb0_DATA7),
  .hps_io_gpio1_io0                                              (hps_gpio1_io0),
  .hps_io_gpio1_io1                                              (hps_gpio1_io1),
  .hps_io_gpio1_io4                                              (hps_gpio1_io4),
  .hps_io_gpio1_io5                                              (hps_gpio1_io5),
  .hps_io_gpio1_io19                                             (hps_gpio1_io19),
  .hps_io_gpio1_io20                                             (hps_gpio1_io20),
  .hps_io_gpio1_io21                                             (hps_gpio1_io21),

  // HPS EMIF
  .hps_emif_pll_ref_clk_clk                                      (hps_emif_pll_ref_clk),
  .hps_emif_mem_mem_ck                                           (hps_emif_mem_mem_ck),
  .hps_emif_mem_mem_ck_n                                         (hps_emif_mem_mem_ck_n),
  .hps_emif_mem_mem_a                                            (hps_emif_mem_mem_a),
  .hps_emif_mem_mem_act_n                                        (hps_emif_mem_mem_act_n),
  .hps_emif_mem_mem_ba                                           (hps_emif_mem_mem_ba),
  .hps_emif_mem_mem_bg                                           (hps_emif_mem_mem_bg),
  .hps_emif_mem_mem_cke                                          (hps_emif_mem_mem_cke),
  .hps_emif_mem_mem_cs_n                                         (hps_emif_mem_mem_cs_n),
  .hps_emif_mem_mem_odt                                          (hps_emif_mem_mem_odt),
  .hps_emif_mem_mem_reset_n                                      (hps_emif_mem_mem_reset_n),
  .hps_emif_mem_mem_par                                          (hps_emif_mem_mem_par),
  .hps_emif_mem_mem_alert_n                                      (hps_emif_mem_mem_alert_n),
  .hps_emif_mem_mem_dqs                                          (hps_emif_mem_mem_dqs),
  .hps_emif_mem_mem_dqs_n                                        (hps_emif_mem_mem_dqs_n),
  .hps_emif_mem_mem_dq                                           (hps_emif_mem_mem_dq),
  .hps_emif_mem_mem_dbi_n                                        (hps_emif_mem_mem_dbi_n),
  .hps_emif_oct_oct_rzqin                                        (hps_emif_oct_oct_rzqin)
);

// Si5338 Programmable Oscillator I2C Master

output_buf_i2c u_txclk_i2c_scl_buf (
  .datain   ( 1'b0               ),
  .padio   ( hdmi_txclk_i2c_scl    ), 
  .oe       ( txclk_i2c_master_scl_oe ),
  .dataout  ( txclk_i2c_master_scl_in )
);

output_buf_i2c u_txclk_i2_sda_buf (
  .datain   ( 1'b0               ),
  .padio   ( hdmi_txclk_i2c_sda    ), 
  .oe       ( txclk_i2c_master_sda_oe ),
  .dataout  ( txclk_i2c_master_sda_in )
);

endmodule