################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

package require ::quartus::project

# Should be in output_files directory to generate binaries
cd ../output_files

puts "# INFO : Add first-stage-bootloader to SOF to create final binary files"

# Set by project_build.tcl (-hps_hex=...). Must be the Yocto-built
# u-boot-spl-dtb.hex from the same build as the SD card image: the SPL and the
# SD card's U-Boot are a matched pair.
if {![info exists hps_hex] || $hps_hex eq ""} {
    puts "ERROR: hps_hex not set. Run via project_build.tcl with -hps_hex=<yocto>/u-boot-spl-dtb.hex"
    exit 1
}
puts "# INFO : Using U-Boot SPL hex: $hps_hex"

# The boot mode comes from HPS_INITIALIZATION, set when the project was created.
# Post-processing for the other mode would give files that don't boot.
set qsf_fh [open ../ag7_wt3_top.qsf]
set project_fpga_first [regexp {HPS_INITIALIZATION\s+"AFTER INIT_DONE"} [read $qsf_fh]]
close $qsf_fh
if {$fpga_first != $project_fpga_first} {
    set mode [expr {$project_fpga_first ? "FPGA-first" : "HPS-first"}]
    puts "ERROR: the project was created for $mode boot. Post-process with[expr {$project_fpga_first ? "" : "out"}] -fpga_first,"
    puts "       or recreate it with: quartus_py create_vds_systems.py --create[expr {$fpga_first ? " --fpga-first" : ""}]"
    exit 1
}

# Without full IP licences, the Assembler writes only an OpenCore Plus
# evaluation image, ag7_wt3_top_time_limited.sof.
set time_limited [expr {![file exists ag7_wt3_top.sof] && [file exists ag7_wt3_top_time_limited.sof]}]

if {$fpga_first == 1} {
    if {$time_limited} {
        puts "# INFO : OpenCore Plus evaluation build: using ag7_wt3_top_time_limited.sof"
        exec -ignorestderr -- quartus_pfg -c ag7_wt3_top_time_limited.sof ag7_wt3_fpgafirst_time_limited.sof -o hps_path=$hps_hex
        puts "# INFO : Created ag7_wt3_fpgafirst_time_limited.sof. The IPs run while the Programmer stays"
        puts "#        connected over JTAG, and stop about an hour after it disconnects."
    } else {
        exec -ignorestderr -- quartus_pfg -c ag7_wt3_top.sof ag7_wt3_fpgafirst.sof -o hps_path=$hps_hex
    }
} else {
    if {$time_limited} {
        puts "ERROR: only an OpenCore Plus evaluation image (ag7_wt3_top_time_limited.sof) was found."
        puts "       The HPS-first flow needs full IP licences. Use the FPGA-first flow to evaluate:"
        puts "       quartus_py create_vds_systems.py --create --fpga-first"
        exit 1
    }
    exec -ignorestderr -- quartus_pfg -c ag7_wt3_top.sof ag7_wt3_hpsfirst.rbf -o hps_path=$hps_hex -o hps=on
}
