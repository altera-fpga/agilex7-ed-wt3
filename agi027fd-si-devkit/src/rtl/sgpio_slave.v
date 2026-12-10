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




//Filename: sgpio_slave.v
//Anthor: Anna Gu
//Description: synchronized serial interface with four signals, act as slave
//revision: 1.0
//revision history: 21-3-1
 
module sgpio_slave (
  input         i_rstn,
  output[7:0]   o_user_sw,        //the value of user_sw that slave gets from master 
  input[7:0]    i_user_led,       //the value of user_led that slave intends to drive 
  output        o_user_sw_valid,  //=1: o_user_sw is the active value driven by master.
  output        o_miso,           //master input slave output of the synchronized serial interface
  input         i_clk,            //clock of the synchronized serial interface
  input         i_sync,           //frame start of the synchronized serial interface, =1: the start of a frame
  input         i_mosi            //master output slave input of the synchronized serial interface
);

 reg [7:0] S_o_data_shift;
 reg [7:0] S_i_data_shift;
 reg [7:0] S_o_user_sw;
 reg [1:0] S_o_user_sw_valid;

 
 assign o_miso          = S_o_data_shift[0];
 assign o_user_sw       = S_o_user_sw;
 assign o_user_sw_valid = S_o_user_sw_valid[1];
 
 always @(posedge i_clk or negedge i_rstn)
  begin
    if(!i_rstn) 
	   S_o_user_sw <= 8'd0;
    else if (i_sync) 
	  S_o_user_sw  <= S_i_data_shift;
	else 
	  S_o_user_sw <= S_o_user_sw;
 end

 always @(posedge i_clk or negedge i_rstn)
  begin
    if(!i_rstn) 
	   S_i_data_shift <= 8'd0;
    else 
	  S_i_data_shift  <= {i_mosi, S_i_data_shift[7:1]};
  end
 
 always @(posedge i_clk or negedge i_rstn)
  begin
    if(!i_rstn) 
	   S_o_user_sw_valid <= 2'b00;
    else if (i_sync && (!S_o_user_sw_valid[1])) 
	  S_o_user_sw_valid <= S_o_user_sw_valid + 1'b1;
	else 
	  S_o_user_sw_valid <= S_o_user_sw_valid;
 end
 
 always @(posedge i_clk or negedge i_rstn)
  begin
    if(!i_rstn) 
	  S_o_data_shift <= 8'b11111111;
    else if (i_sync)
	  S_o_data_shift <= i_user_led;
    else
	  S_o_data_shift <= {1'b1, S_o_data_shift[7:1]};
  end

 
endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "DJcA+DmaXmuBf9RUKVnvcKV0P3pmtGb5YC3fv8p7NsYY0CKPLoQFmLHoDddEfeGg37OG385/2ZL3Kau3szlbVClfUWkKWLbSo1bCSp9rgHH/2Lp1ROiT1UHgv6pIuopr0cYr5sRau+yGbgWp/rgQB0sLqozeKX17nEcrB6P6OER2IgoSVGe5EkqISepSNq+HdNvzyR4n3QB85g2cKRlIwlLmkzKmbDA4N21IzlEc9tUzAt9xn1BNOZEz6QK7LMlbiXj7aTTYrR4ByG21emlD9VwC1kQklHqsdDscU9voIu9UA4y57Ij0SKhQxXMQt5FsDK0a2WBP6WLgHl/PGZdVqoAtrC3KQ1erbdkAvcIgQA7NnMELFqDok+9LJHGNO2X8YO1gRu/2fvef11d3ztydPaiOhyny1tvzyPNi50+9HjntR+UllbCp2cBWp90VrNnsDmbZVZdwyH27GVS2UR23Gv9BZuCP9lq49K5dvc2ATRzlVlxsT+5j40rvDgptGX4wk86lxCa4TdxXC37BKdVb1ZQYVpQHakTBTYn7hfBcT43SKRdDi7c7hOhwGnRq3wVU7TUrwSO+0C+ygsj0Zooik6ADzFCkUk7zkdbL/UCutJcMAoj5oDzycMa5idW6XA9+uvgHPMvuGvMXnAxJnECdJPSXbGVxnPsfJKrTbt6Aztzqt41AQe+ZM2kX7lmhymEoaFzhcb94hws9pjvkuvFkzMwgSN3U6e70bjwlPBr54PkAAzKtojgDL/zS5rf75lMKQvkaIQ/y5Qusncij9B+62TaM5KRwjmcwezUW703OxD9O1E898qwAUwy03RYQZEJPPDptBQnsvkuQhYaRqyVxQdwU4RRjTaw0MJBBH1QQK+2k32wGPL46fJfrK+ILiAq+BXHYzS/8uBpO7MkZyZnnvh43BO/p8zMHpmIU4+hjigHrBXb9U03cZCstOTMOZiBk0sQiB7pUiKGW5VjV/xJE3I60gZMNziUJL3se+e086NrVWgKlK25fNAaS9nWh4GPg"
`endif