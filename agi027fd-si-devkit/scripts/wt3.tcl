################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

# WT3 pre-flow script (PRE_FLOW_SCRIPT_FILE). Quartus runs it from the project
# directory at the start of every compile, so fixes to generated IP files here
# also survive regenerating the IP from the GUI.

source scripts/hdmi.tcl

# Visual Design Studio output directory for the pipeline's IP.
set wt3_vds_ip_dir ./gen/vds/wt3_pipeline/ip

# ----------------------------------------------------
# 3D LUT SDC: constrain only the first synchronizer stage
# ----------------------------------------------------
# The 24.9.0 SDC's *u_flop_primitive targets also match the second stage, whose
# 600 MHz stage-to-stage paths then set the max_skew budget of the 100 MHz
# control crossing. Does nothing if the IP SDC no longer uses that pattern.
foreach lut_sdc [glob -nocomplain $wt3_vds_ip_dir/*/intel_vvp_3d_lut_core_*/synth/src_hdl/intel_vvp_3d_lut.sdc] {
    set fp [open $lut_sdc r]
    set sdc_data [read $fp]
    close $fp
    set patched [string map [list {|*u_flop_primitive|out_data"} {|*gen_flop_primitive\[0\].u_flop_primitive|out_data"}] $sdc_data]
    if {$patched ne $sdc_data} {
        set fp [open $lut_sdc w]
        puts -nonewline $fp $patched
        close $fp
        puts "Info: $lut_sdc: max_skew targets limited to the first synchronizer stage"
    }
}
