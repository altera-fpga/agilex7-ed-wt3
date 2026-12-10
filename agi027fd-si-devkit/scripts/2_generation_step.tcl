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
package require ::quartus::vds

# VDS needs an X display even in batch mode; without one create/save of a system
# fails with "Failed to create initial save of system".
if {![info exists ::env(DISPLAY)] || $::env(DISPLAY) eq ""} {
    post_message -type error "DISPLAY is not set. Run this flow via scripts/create_vds_systems.py, or export DISPLAY against an Xvfb server."
    exit 1
}

set script_dir [file normalize [file dirname [info script]]]

if {[is_project_open]} {
    project_close
}

cd $script_dir/..
project_open ag7_wt3_top

puts "# INFO : WT3 Pipeline VDS system creation"
source $script_dir/vds/create_system.tcl

puts "# INFO : WT3 Pipeline synthesis files generation"
# create_system.tcl leaves the top-level system open; only hps_subsys is closed.
if {[vds::get_current_system] ne "wt3_pipeline"} {
    vds::open_system wt3_pipeline
}
vds::generate_system -synthesis VERILOG -parallel -clear_output_directory

puts "# INFO : Writing VDS file assignments into the project"
vds::update_project_setting -no_entity

export_assignments
project_close

puts "# INFO : Modifying generated files"
set filename "ag7_wt3_top.qsf"
set filepointer [open $filename]
set lines [split [read $filepointer] "\n"]

# Add hssi_param_assignment.tcl to beginning of qsf file after header
if {[lsearch $lines "source hssi_param_assignment.tcl"] == -1} {
    set lines [linsert $lines [lsearch $lines "*-name TOP_LEVEL_ENTITY ag7_wt3_top*"] "source hssi_param_assignment.tcl"]
}

# Add SDC files if not already included
if {[lsearch $lines "src/sdc/ag7_wt3.sdc"] == -1} {
    lappend lines "set_global_assignment -name SDC_FILE src/sdc/ag7_wt3.sdc"
}
if {[lsearch $lines "src/sdc/jtag.sdc"] == -1} {
    lappend lines "set_global_assignment -name SDC_FILE src/sdc/jtag.sdc"
}

set filename "ag7_wt3_top.qsf"
set filepointer [open $filename w]
puts $filepointer [join $lines "\n"]
close $filepointer

cd $script_dir
