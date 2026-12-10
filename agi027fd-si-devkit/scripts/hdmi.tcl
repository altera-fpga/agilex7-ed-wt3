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



set fileset_lang VERILOG;

# Visual Design Studio writes generated IP here, one level shallower than the
# Platform Designer tree it replaces (rtl/ip/<system>/<ip>/<subip>/synth).
set vds_ip_dir ./gen/vds/wt3_pipeline/ip

# ----------------------------------------------------
# Search sdc file for rx_phy_12g
# ----------------------------------------------------
if { $fileset_lang eq "VERILOG" } {
set rx_phy_12G_files [glob $vds_ip_dir/*/*/synth/rx_phy_12g.v]
} else {
set rx_phy_12G_files [glob $vds_ip_dir/*/*/synth/rx_phy_12g.vhd]
}

set fp [open "$rx_phy_12G_files" r]
set rx_file_data [read $fp]
close $fp

set line [split $rx_file_data]
set rx_sdc_name "test"
foreach string $line {
     if { [string match *directphy_f* $string] } {
        set rx_sdc_name $string
     }
}

# ----------------------------------------------------
# Search sdc file for rx_phy_12g
# ----------------------------------------------------
if { $fileset_lang eq "VERILOG" } {
set tx_phy_12G_files [glob $vds_ip_dir/*/*/synth/tx_phy_12g.v]
} else {
set tx_phy_12G_files [glob $vds_ip_dir/*/*/synth/tx_phy_12g.vhd]
}

set fp [open "$tx_phy_12G_files" r]
set tx_file_data [read $fp]
close $fp

set line [split $tx_file_data]
set tx_sdc_name "test"
foreach string $line {
     if { [string match *directphy_f* $string] } {
        set tx_sdc_name $string
     }
}

# ----------------------------------------------------
# Search sdc file for rx_phy_12g
# ----------------------------------------------------
set sdc_files [glob $vds_ip_dir/*/*/*/*directphy_f_*.sdc]
foreach sdc_list $sdc_files {
    if {[lsearch -regexp $sdc_list $rx_sdc_name] != -1 } {
        #do nothing
    } elseif {[lsearch -regexp $sdc_list $tx_sdc_name] != -1 } {
        #do nothing
    } else {
        #remove assignment in the sdc files
        set blank_file [open "dummy_sdc.sdc" "w"]
        close $blank_file
        file rename -force "dummy_sdc.sdc" $sdc_list
    }
}
