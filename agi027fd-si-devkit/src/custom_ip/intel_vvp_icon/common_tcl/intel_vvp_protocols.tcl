################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

package require -exact qsys 22.1

# +--------------------------------------------------------------------------------------------------------------------
# |
# | Name:        intel_vvp_protocols.tcl
# |
# | Description: This package provides construction and validation procedures which should be used when constructing
# |              interfaces conforming to the VVP specifications.
# |
# | Notes:       Interface assignments are used to transfer information between each of the procedures in this
# |              package. They are also used to save information to the sopcinfo file for use by downstream tools.
# |
# | Author:      Vivek Gowri-Shankar
# |
# +--------------------------------------------------------------------------------------------------------------------

package provide intel_vvp_st_format 1.0
package provide intel_vvp_mm_format 1.0

# +--------------------------------------------------------------------------------------------------------------------
# | Define a namespace for this package to declare and define constants for the vvp protocols.
# +--------------------------------------------------------------------------------------------------------------------
namespace eval ::intel_vvp_st_format {

    # Package constants
    variable ctrl_length             4
    variable ctrl_width             16

    # Interface properties
    variable valid_intf_type                {vvp_ccd vvp_ctrl  vvp_data  vvp_token}
    variable valid_ccd_intf_properties      {BITS_PER_SAMPLE NUMBER_OF_COLOR_PLANES PIXELS_IN_PARALLEL}
    variable valid_ctrl_intf_properties     {}
    variable valid_data_intf_properties     {BITS_PER_SAMPLE NUMBER_OF_COLOR_PLANES PIXELS_IN_PARALLEL}
    variable valid_token_intf_properties    {}

    # Interface wire roles
    variable required_ccd_roles             {tdata tvalid tready tlast tuser}
    variable required_ctrl_roles            {tdata tvalid tready tlast tuser}
    variable required_data_roles            {tdata tvalid tready tlast tuser}
    variable required_token_roles           {tdata tvalid tready}
}


# +--------------------------------------------------------------------------------------------------------------------
# | is_vvp_intf    - this procedure allows you check whether the interface is declared as a video & vision
# |                  processing streaming interface. It does not check its initialization
# | interface_name   The name of the interface to check
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::is_vvp_intf { interface_name } {
    variable valid_intf_type

    set interface_type [get_interface_assignment $interface_name "intel_vvp_st_format.INTF_TYPE"]

    # Ensure that the vvp interface type is valid
    if {[lsearch -exact $valid_intf_type $interface_type] == -1} {
        return ""
    }

    return $interface_type
}


# +--------------------------------------------------------------------------------------------------------------------
# | get_intf_valid_properties - this procedure returns the valid properties for the given interface type
# |
# | interface_type   The type of the interface
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::get_intf_valid_properties {interface_type} {
    variable valid_ccd_intf_properties
    variable valid_ctrl_intf_properties
    variable valid_data_intf_properties
    variable valid_token_intf_properties

    if { [string equal $interface_type "vvp_ccd"] } {
        return $valid_ccd_intf_properties
    } elseif { [string equal $interface_type "vvp_ctrl"] } {
        return $valid_ctrl_intf_properties
    } elseif { [string equal $interface_type "vvp_data"] } {
        return $valid_data_intf_properties
    }  elseif { [string equal $interface_type "vvp_token"] } {
        return $valid_token_intf_properties
    } else {
        return ""
    }
}

# +--------------------------------------------------------------------------------------------------------------------
# | get_intf_required_roles - This procedure returns the wire roles required for the given interface.
# |                           The roles may vary depending on the interface property values which must be set
# |
# | interface_name   The name of the interface to validate
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::get_intf_required_roles {interface_name} {
    variable required_ccd_roles
    variable required_ctrl_roles
    variable required_data_roles
    variable required_token_roles
    
    set interface_type [get_intf_type $interface_name]

    if { [string equal $interface_type "vvp_ccd"] } {
        return $required_ccd_roles
    } elseif { [string equal $interface_type "vvp_ctrl"] } {
        return $required_ctrl_roles
    } elseif { [string equal $interface_type "vvp_data"] } {
        return $required_data_roles
    }  elseif { [string equal $interface_type "vvp_token"] } {
        return $required_token_roles
    } else {
        return ""
    }
}


# +--------------------------------------------------------------------------------------------------------------------
# | get_intf_tag - this procedure returns the tag for the given interface type
# |
# | interface_type   The type of the interface
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::get_intf_tag {interface_type} {

    if { [string equal $interface_type "vvp_ccd"] } {
        return "ccd"
    } elseif { [string equal $interface_type "vvp_ctrl"] } {
        return "ctrl"
    } elseif { [string equal $interface_type "vvp_data"] } {
        return "data";
    }  elseif { [string equal $interface_type "vvp_token"] } {
        return "token";
    } else {
        return ""
    }
}


# +--------------------------------------------------------------------------------------------------------------------
# | set_intf_type  - this procedure allows you to configure the type of a video & vision processing streaming interface.
# |
# | interface_name   The name of the interface to configure
# | interface_type   The type to set (vvp_ccd, vvp_ctrl, vvp_data or vvp_token)
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::set_intf_type { interface_name interface_type } {
    variable valid_intf_type

    # Ensure that the vvp interface type is valid
    if {[lsearch -exact $valid_intf_type $interface_type] == -1} {
        error [format "intel_vvp_st_format::set_intf_type: The interface type %s is not allowed for %s. Permitted values are: %s." $interface_type $interface_name $valid_intf_type]
    }

    set_interface_assignment $interface_name "intel_vvp_st_format.INTF_TYPE" $interface_type
}


# +--------------------------------------------------------------------------------------------------------------------
# | get_intf_type - this procedure allows you to query the type of a video & vision processing streaming interface.
# |                 The type must have been set prior to calling this function
# |
# | interface_name   The name of the interface to query
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::get_intf_type { interface_name } {
    variable valid_intf_type

    set interface_type [is_vvp_intf $interface_name]

    # Ensure that the vvp interface type is valid
    if {[string equal $interface_type ""]} {
        error [format "intel_vvp_st_format::get_intf_type: The interface type of %s was not initialized properly. Permitted values are: %s." $interface_name $valid_intf_type]
    }

    return $interface_type
}


# +--------------------------------------------------------------------------------------------------------------------
# | set_intf_property - this procedure allows you to configure the top level properties of a typed
# |                     video & vision processing streaming interface.
# |
# | interface_name   The name of the interface to configure
# | property_name    The name of the property to set (
# | value            The value of the property
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::set_intf_property {interface_name property_name value} {

    set interface_type [get_intf_type $interface_name]
    set valid_intf_properties [get_intf_valid_properties $interface_type]
    set interface_tag [get_intf_tag $interface_type]


    # Check that the property name is valid
    if {[lsearch -exact $valid_intf_properties $property_name] == -1} {
        error [format "intel_vvp_st_format::set_intf_property: The property %s is not a valid property for a video & vision processing %s interface. Permitted values are %s" $property_name $interface_type $valid_intf_properties]
    }

    # Store the property
    set_interface_assignment $interface_name "intel_vvp_st_format.${interface_tag}.${property_name}" $value
}


# +--------------------------------------------------------------------------------------------------------------------
# | get_intf_property - this procedure allows you to query the top level properties of a video & vision processing
# |                     streaming interface.
# |
# | interface_name   The name of the interface to configure
# | property_name    The name of the property to get
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::get_intf_property {interface_name property_name} {

    set interface_type [get_intf_type $interface_name]
    set valid_intf_properties [get_intf_valid_properties $interface_type]
    set interface_tag [get_intf_tag $interface_type]


    # Check that the property name is valid
    if {[lsearch -exact $valid_intf_properties $property_name] == -1} {
        error [format "intel_vvp_st_format::get_intf_property: The property %s is not a valid property for a video & vision processing %s interface. Permitted values are $s." $property_name $interface_type $valid_intf_properties]
    }

    set value [get_interface_assignment $interface_name "intel_vvp_st_format.${interface_tag}.${property_name}"]

    return $value
}


# +--------------------------------------------------------------------------------------------------------------------
# | _validate_intf_property - this procedure checks that all the top level properties of a video & vision processing
# |                           streaming interface were set.
# |
# | interface_name   The name of the interface to validate
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::_validate_intf_property {interface_name} {

    set interface_type [get_intf_type $interface_name]
    set valid_intf_properties [get_intf_valid_properties $interface_type]
    set interface_tag [get_intf_tag $interface_type]

    foreach prop $valid_intf_properties {
        set value [get_interface_assignment $interface_name "intel_vvp_st_format.${interface_tag}.${prop}"]
        if {$value == ""} {
            error [format "intel_vvp_st_format::_validate_intf_property: The %s property for the %s interface %s was not initialized." $prop $interface_type $interface_name]
        }
    }
}


# +--------------------------------------------------------------------------------------------------------------------
# | Check that the specified interface has the correct ports
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::_validate_intf_ports {interface_name} {
    set intf_required_roles [get_intf_required_roles $interface_name]

    foreach port [get_interface_ports $interface_name] {
        set role [get_port_property $port ROLE]
        set roles($role) true

        if { [lsearch -exact $intf_required_roles $role] == -1 } {
            error [format "intel_vvp_st_format::_validate_intf_ports: Interface %s has a port %s with unknown role %s." $interface_name $port $role]
        }
    }

    foreach required_role $intf_required_roles {
        if { ![info exists roles($required_role)] } {
            error [format "intel_vvp_st_format::_validate_intf_ports: Interface %s does not have a port with the role %s." $interface_name $required_role]
        }
    }
}


# +--------------------------------------------------------------------------------------------------------------------
# | This proceedure is used to actually validate the construction of the specified interface. This proceedure
# | should be called after all calls to set_packet_property for the specified interface.
# +--------------------------------------------------------------------------------------------------------------------
proc ::intel_vvp_st_format::intf_validate {interface_name} {
    
    variable ctrl_width
    
    _validate_intf_property $interface_name

    _validate_intf_ports $interface_name
    
    set interface_type          [get_intf_type $interface_name]
    set ctrl_width_in_bytes     [vvp_ceil  $ctrl_width   8]

    foreach port [get_interface_ports $interface_name] {
        set role [get_port_property $port ROLE]
        if {$role == "tdata"} {
            set data_width [get_port_property $port WIDTH_VALUE]
        }
        if {$role == "tuser"} {
            set user_width [get_port_property $port WIDTH_VALUE]
        }
    }


    if { [string equal $interface_type "vvp_ccd"] } {

        set bps                    [get_intf_property   $interface_name   "BITS_PER_SAMPLE"]
        set ncol                   [get_intf_property   $interface_name   "NUMBER_OF_COLOR_PLANES"]
        set pip                    [get_intf_property   $interface_name   "PIXELS_IN_PARALLEL"]

        set bytes_per_pixel        [vvp_max   [vvp_ceil [expr {$bps * $ncol}] 8]       $ctrl_width_in_bytes]
        set expected_byte_width    [expr {$bytes_per_pixel * $pip}]
        set expected_width         [expr {$expected_byte_width * 8}]

        if { $data_width != $expected_width } {
            error [format "intel_vvp_st_format::intf_validate: The video & vision processing ccd interface %s data port width (%d) does not match with its assignments: max(ceil(%d(bps) x %d(num colors), 8), 16) x %d(pix in parallel) x 8" $interface_name $data_width $bps $ncol $pip]
        }
        if { $user_width != $expected_byte_width } {
            error [format "intel_vvp_st_format::intf_validate: The video & vision processing data interface %s user port width (%d) does not match with its assignments: max(ceil(%d(bps) x %d(num colors), 8), 16) x %d(pix in parallel)" $interface_name $user_width $bps $ncol $pip]
        }

        # Tag the version once validated
        set_interface_assignment $interface_name intel_vvp_st_format.ccd.version 1.0

    } elseif { [string equal $interface_type "vvp_data"] } {

        set bps                    [get_intf_property   $interface_name   "BITS_PER_SAMPLE"]
        set ncol                   [get_intf_property   $interface_name   "NUMBER_OF_COLOR_PLANES"]
        set pip                    [get_intf_property   $interface_name   "PIXELS_IN_PARALLEL"]

        set bytes_per_pixel        [vvp_max   [vvp_ceil [expr {$bps * $ncol}] 8]       $ctrl_width_in_bytes]
        set expected_byte_width    [expr {$bytes_per_pixel * $pip}]
        set expected_width         [expr {$expected_byte_width * 8}]

        if { $data_width != $expected_width } {
            error [format "intel_vvp_st_format::intf_validate: The video & vision processing data interface %s data port width (%d) does not match with its assignments: max(ceil(%d(bps) x %d(num colors), 8), 16) x %d(pix in parallel) x 8" $interface_name $data_width $bps $ncol $pip]
        }
        if { $user_width != $expected_byte_width } {
            error [format "intel_vvp_st_format::intf_validate: The video & vision processing data interface %s user port width (%d) does not match with its assignments: max(ceil(%d(bps) x %d(num colors), 8), 16) x %d(pix in parallel)" $interface_name $user_width $bps $ncol $pip]
        }

        # Tag the version once validated
        set_interface_assignment $interface_name intel_vvp_st_format.data.version 1.0


    } elseif { [string equal $interface_type "vvp_ctrl"] } {
        variable ctrl_width

        if { $data_width != $ctrl_width } {
            error [format "intel_vvp_st_format::intf_validate: The video & vision processing control interface %s, data port width (%d) does not match with the constant ctrl_width (%d)" $interface_name $data_width $ctrl_width]
        }
        if { $user_width != 2 } {
            error [format "intel_vvp_st_format::intf_validate: The video & vision processing control interface %s user port width (%d) does not match with its expected value 2" $interface_name $user_width]
        }

        # Tag the version once validated
        set_interface_assignment $interface_name intel_vvp_st_format.ctrl.version 1.0

    } elseif { [string equal $interface_type "vvp_st_token"] } {
        # Tag the version once validated
        set_interface_assignment $interface_name intel_vvp_st_format.token.version 1.0
    }
}

# +--------------------------------------------------------------------------------------------------------------------
# | Define a namespace for this package to declare and define constants for the vvp protocols.
# +--------------------------------------------------------------------------------------------------------------------
namespace eval ::intel_vvp_mm_format {

    # Package constants, the slave interfaces are 32 bits wide
    variable slave_width             32
    variable slave_bus_byte_width    [expr $slave_width / 8]

    # The first 64 registers are reserved for the compile-time parameterization (PID_VID and VERSION_NUMBER are common, the rest are core-specific)
    # These are serviced with the ro_reg_servicer front-end
    variable read_only_params        64

    # The next 8 registers are reserved for interrupts parameterization and handling, managed by core schedulers
    variable interrupts_num_regs     8

    # The next 8 registers are reserved for the image_info structure
    # These are write registers in external mode (with optional debug readback if requested) and optional read-only debug registers in internal mode
    variable image_info_num_regs     8
    
    # The remainder of the slave register map is core-specific
}


