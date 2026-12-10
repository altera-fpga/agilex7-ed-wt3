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
package require cmdline

#Possible option support
variable ::argv0 $::quartus(args)

# Pull value options (-hps_hex, -num_cpus) out of argv before cmdline sees them:
# cmdline::getoptions mis-parses values containing hyphens, such as a path
# ending in u-boot-spl-dtb.hex. Accepts "-opt value" and "-opt=value".
proc extract_value_opt {argv_name name default} {
    upvar 1 $argv_name argv
    set val $default
    set out {}
    set n [llength $argv]
    for {set i 0} {$i < $n} {incr i} {
        set tok [lindex $argv $i]
        if {$tok eq "-$name" || $tok eq "--$name"} {
            set val [lindex $argv [expr {$i + 1}]]
            incr i
        } elseif {[string match "-$name=*" $tok] || [string match "--$name=*" $tok]} {
            set val [string range $tok [expr {[string first "=" $tok] + 1}] end]
        } else {
            lappend out $tok
        }
    }
    set argv $out
    return $val
}

set hps_hex  [extract_value_opt ::argv hps_hex  ""]
set num_cpus [extract_value_opt ::argv num_cpus 2]

set options {
    { "clean"        "0" "Cleaning" }
    { "create"       "0" "Creation" }
    { "generate"     "0" "Generation" }
    { "compile"      "0" "Compilation" }
    { "postprocess"  "0" "Postprocessing" }
    { "fpga_first"   "0" "fpga_first" }
}

set usage "quartus_sh -t project_build.tcl (-clean) (-create) (-generate) (-compile) (-postprocess) (-fpga_first) (-hps_hex=?) (-num_cpus=?)"

try {
    array set opts_hash [::cmdline::getoptions ::argv $options $usage]
} trap {CMDLINE USAGE} {msg o} {
    # Trap the usage signal, print the message, and exit the application.
    puts "----"
    puts $msg
    exit 1
}

set do_clean       0
set do_create      0
set do_generate    0
set do_compilation 0
set do_postprocess 0
set fpga_first     0

if {  $opts_hash(clean)       } { set do_clean 1 }
if {  $opts_hash(create)      } { set do_create 1 }
if {  $opts_hash(generate)    } { set do_generate 1 }
if {  $opts_hash(compile)     } { set do_compilation 1 }
if {  $opts_hash(postprocess) } { set do_postprocess 1 }
if {  $opts_hash(fpga_first)  } { set fpga_first 1 }

# With no step flags, print the supported sequence rather than running
# everything in one process: on Quartus 26.3, creation and VDS generation in
# one quartus_sh process crashes, and post-processing needs -hps_hex.
if { ($do_clean == 0) && ($do_create == 0) && ($do_generate == 0) && ($do_compilation==0) && ($do_postprocess == 0)} {
    puts "Usage: $usage"
    puts ""
    puts "Run the steps separately, from scripts/. The boot mode is fixed when the"
    puts "project is created, so each mode is its own build."
    puts ""
    puts "HPS-first:"
    puts "  quartus_py create_vds_systems.py --create"
    puts "  quartus_sh -t project_build.tcl -compile"
    puts "  ./build_qspi_boot.sh <u-boot-spl-dtb.hex>         (core RBF + QSPI .jic)"
    puts ""
    puts "FPGA-first:"
    puts "  quartus_py create_vds_systems.py --create --fpga-first"
    puts "  quartus_sh -t project_build.tcl -compile"
    puts "  quartus_sh -t project_build.tcl -postprocess -fpga_first -hps_hex=<u-boot-spl-dtb.hex>"
    puts "                                                    (SOF with the HPS bootloader)"
    puts ""
    puts "The hex must be the u-boot-spl-dtb.hex from the same Yocto build as the SD card image."
    exit 1
}

# Post-processing bakes the U-Boot SPL into the output files. The repo ships no
# SPL: it must be the one from the same Yocto build as the SD card image.
if { ($do_postprocess == 1) && ($hps_hex eq "") } {
    puts "----"
    puts "ERROR: -hps_hex is required for post-processing. Pass the Yocto-built"
    puts "       u-boot-spl-dtb.hex that matches the SD card image, e.g."
    puts "       -hps_hex=../src/sw/build/tmp/deploy/images/agilex7_dk_si_agi027fa/u-boot-spl-dtb.hex"
    exit 1
}

#Ensure wd is scripts/
set script_dir [file dirname [info script]]
cd $script_dir

# A relative -hps_hex is taken relative to scripts/. Make it absolute, because
# post-processing runs from output_files/.
if { $do_postprocess == 1 } {
    if { ![file isfile $hps_hex] } {
        puts "----"
        puts "ERROR: -hps_hex file not found (relative to scripts/): $hps_hex"
        exit 1
    }
    set hps_hex [file normalize $hps_hex]
}

if { $do_clean == 1 } {
    set clean_script  "0_cleaning_step.tcl"
    if { [file isfile $clean_script] } {
        puts "##############################################"
        puts "# INFO : Project cleaning                    #"
        puts "##############################################"
        source $clean_script
    }
}

if { $do_create == 1 } {
    set create_script "1_creation_step.tcl"
    if { [file isfile $create_script] } {
        puts "##############################################"
        puts "# INFO : Project creation                    #"
        puts "##############################################"
        source $create_script
    }
}

if { $do_generate == 1 } {
    set generate_script "2_generation_step.tcl"
    if { [file isfile $generate_script] } {
        puts "##############################################"
        puts "# INFO : Project generation                  #"
        puts "##############################################"
        source $generate_script
    }
}

if { $do_compilation == 1 } {
    set compile_script "3_compilation_step.tcl"
    if { [file isfile $compile_script] } {
        puts "##############################################"
        puts "# INFO : Project compilation                 #"
        puts "##############################################"
        source $compile_script
    }
}

if { $do_postprocess == 1 } {
    set postprocess_script "4_postprocessing_step.tcl"
    if { [file isfile $postprocess_script] } {
        puts "##############################################"
        puts "# INFO : Project post-processing             #"
        puts "##############################################"
        source $postprocess_script
    }
}
