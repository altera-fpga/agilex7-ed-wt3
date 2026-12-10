# *******************************************************************************
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided to
# you ("License"). This code and the related documents are provided as is, with no
# express or implied warranties other than those that are expressly stated in the 
# License.
# *******************************************************************************

project(HapiIntelHdmi21Rx)
set(header_files "")
set(source_files "")

# Header files
set(header_files ${header_files} "HapiIntelHdmi21Rx.h")
set(header_files ${header_files} "HapiIntelHdmi21RxPhy.h")
set(header_files ${header_files} "intel_hdmi21_rx_io.h")
set(header_files ${header_files} "intel_hdmi21_rx_phy_io.h")
set(header_files ${header_files} "intel_hdmi21_rx_cvi_io.h")
set(header_files ${header_files} "../intel_hdmi21_rx/inc/intel_hdmi21_rx_cvi_regs.h")
set(header_files ${header_files} "../intel_hdmi21_rx/inc/intel_hdmi21_rx_cvi.h")
set(header_files ${header_files} "../intel_hdmi21_rx/inc/intel_hdmi21_rx_regs.h")
set(header_files ${header_files} "../intel_hdmi21_rx/inc/intel_hdmi21_rx.h")
set(header_files ${header_files} "../intel_hdmi21_rx/inc/intel_hdmi21_rx_edid.h")

# Source files
set(source_files ${source_files} "../intel_hdmi21_rx/src/intel_hdmi21_rx_cvi.c")
set(source_files ${source_files} "../intel_hdmi21_rx/src/intel_hdmi21_rx.c")

set(all_files ${header_files} ${source_files})

# Target
add_library(HapiIntelHdmi21Rx STATIC ${all_files})

target_include_directories(HapiIntelHdmi21Rx PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(HapiIntelHdmi21Rx PUBLIC "../../intel-hdmi21-common/inc")
target_include_directories(HapiIntelHdmi21Rx PUBLIC "../../intel-hdmi21-common/hapi")
target_include_directories(HapiIntelHdmi21Rx PUBLIC "../intel_hdmi21_rx/inc")
target_include_directories(HapiIntelHdmi21Rx PUBLIC "../intel_hdmi21_rx_phy/inc")
target_link_libraries(HapiIntelHdmi21Rx HapiCore HapiIntelHdmi21Common)

target_compile_definitions(HapiIntelHdmi21Rx PRIVATE "${common_compile_definitions}")
target_compile_definitions(HapiIntelHdmi21Rx PRIVATE "HAPI")
target_compile_options(HapiIntelHdmi21Rx PRIVATE "${common_compile_options}")

include(cmake/cpack.cmake OPTIONAL)

## HapiIntelHdmi21PhysicalRx ##################################################
project(HapiIntelHdmi21PhysicalRx)
set(header_files "")
set(source_files "")

# Header files
set(header_files ${header_files} "HapiIntelHdmi21RxPhy.h")
set(header_files ${header_files} "intel_hdmi21_rx_phy_io.h")
set(header_files ${header_files} "../intel_hdmi21_rx_phy/inc/intel_hdmi21_rx_phy.h")

# Source files
set(source_files ${source_files} "../intel_hdmi21_rx_phy/src/intel_hdmi21_rx_phy.c")

set(all_files ${header_files} ${source_files})

# Target
add_library(HapiIntelHdmi21PhysicalRx STATIC ${all_files})

target_include_directories(HapiIntelHdmi21PhysicalRx PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(HapiIntelHdmi21PhysicalRx PUBLIC "../../intel-hdmi21-common/inc")
target_include_directories(HapiIntelHdmi21PhysicalRx PUBLIC "../intel_hdmi21_rx/inc")
target_include_directories(HapiIntelHdmi21PhysicalRx PUBLIC "../intel_hdmi21_rx_phy/inc")
target_link_libraries(HapiIntelHdmi21PhysicalRx HapiCore HapiIntelHdmi21Common)

target_compile_definitions(HapiIntelHdmi21PhysicalRx PRIVATE "${common_compile_definitions}")
target_compile_definitions(HapiIntelHdmi21PhysicalRx PRIVATE "HAPI")
target_compile_options(HapiIntelHdmi21PhysicalRx PRIVATE "${common_compile_options}")


include(cmake/cpack.cmake OPTIONAL)
