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
package require ::quartus::report

# Should be in the project root directory to open project
cd ..

# Check that the right project is open, else open project
set need_to_close_project 0
if {[is_project_open]} {
    if {[string compare $quartus(project) "ag7_wt3_top"]} {
        puts "Project ag7_wt3_top is not open"
        exit 1
    }
    set need_to_close_project 1
} else {
    # Only open if not already open
    if {[project_exists ag7_wt3_top]} {
        project_open ag7_wt3_top
    } else {
        puts "Project ag7_wt3_top does not exist"
        exit 1
    }
    set need_to_close_project 1
}


puts "# INFO : Quartus compilation"

execute_flow -analysis_and_elaboration
execute_flow -compile

puts "# INFO : Report generation"

load_report
puts [write_xml_report quartus_report.xml]
unload_report

# Close project
if {$need_to_close_project} {
    project_close
}

cd scripts
