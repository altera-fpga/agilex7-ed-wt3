################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

# This script specifies two lists for safe files and directories. All other
# files and folders in the root project directory will be deleted during the
# cleaning phase.

# Please double check the list of files and folders in this file before
# running the cleanup phase.

package require ::quartus::project

cd ../
puts "# INFO : Make sure project is closed"

if {[is_project_open]} {
    if {[string compare $quartus(project) "ag7_wt3_top"]} {
        project_close
    }
}

puts "# INFO : Clean the project folder"

# List of safe directories
set safe_directories {
    src/custom_ip
    src/sdc
    src/ip
    src/rtl
    src/sw
    src
    scripts
}

# List of safe files
set safe_files {
    da_drc.dawf
    ag7_wt3_top.v
    ag7_wt3_top.qpf
    hssi_param_assignment.tcl
    quartus.ini
    README.md
    CMakeLists.txt
    .gitignore
    .gitmodules
}


puts "                                                                            "
puts "\033\[01;33m\
\bWarning: Cleaning is a destructive process and you might lose important data.
It will restore the project to its original state at fresh checkout.
\033\[0;37;40m"
puts "         It is recommended to take a backup of the project folder and double"
puts "         check the list of items to be excluded from the cleaning script.   "
puts "         They are store in the lists:                                       "
puts "             safe_directories                                               "
puts "             safe_files                                                     "
puts "                                                                            "
puts "                                                                            "
puts "Files to be preserved as part of this clean-up: $safe_files                 "
puts "Directories to be preserved as part of this clean-up: $safe_directories     "
puts "\033\[01;33m[]All other files and folders will be deleted!\033\[0;37;40m    "
puts "Note: In the src/ subdirectory all files and directories,                  "
puts "not listed above as well as all generated subdirectories will also be       "
puts "deleted.                                                                    "
puts "                                                                            "
puts "Are you sure you want to continue with the cleaning process (Yes)?          "

gets stdin confirm

if {[string match $confirm Yes]} {
    puts "Cleaning is in progress..."
} else {
    puts "Cleaning process is aborted."
    exit
}

# Clean top level directories
foreach f [glob -nocomplain -type d *] {
    if {[lsearch $safe_directories $f] == -1} {
        puts "Deleting directory: $f"
        file delete -force $f
    }
}

# Clean top level files
foreach f [glob -nocomplain -type f *] {
    if {[lsearch $safe_files $f] == -1} {
        puts "Deleting file: $f"
        file delete -force $f
    }
}

#Clean within remaining directories
foreach dir {src} {
    foreach d_sub [glob -nocomplain -type d ${dir}/*] {
        if {[lsearch $safe_directories $d_sub] == -1} {
            puts "Deleting directory: $d_sub"
            file delete -force $d_sub
        }
    }

    foreach f [glob -nocomplain -type f ${dir}/*] {
        if {[lsearch $safe_files $f] == -1} {
            puts "Deleting file: $f"
            file delete -force $f
        }
    }
}

cd ./scripts