################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

package require ::quartus::vds

# Builds every Visual Design Studio system for the design, bottom up: a
# subsystem must be saved before the system that instantiates it can reference
# it. wt3_pipeline nests hps_subsys, so hps_subsys is built first.
#
# Expects an open Quartus project and a DISPLAY (see scripts/create_vds_systems.py).
# Leaves the top-level system open for vds::generate_system.

set vds_dir [file normalize [file dirname [info script]]]

foreach subsystem {hps_subsys wt3_pipeline} {
    puts "# INFO : VDS system creation - $subsystem"
    source $vds_dir/subsystems/$subsystem.tcl
}
