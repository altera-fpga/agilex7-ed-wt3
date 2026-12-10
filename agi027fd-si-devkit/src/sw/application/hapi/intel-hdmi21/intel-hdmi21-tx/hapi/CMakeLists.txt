# *******************************************************************************
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided to
# you ("License"). This code and the related documents are provided as is, with no
# express or implied warranties other than those that are expressly stated in the 
# License.
# *******************************************************************************

project(HapiIntelHdmi21Tx)
set(header_files "")
set(source_files "")

# Header files
set(header_files ${header_files} "HapiIntelHdmi21Tx.h")
set(header_files ${header_files} "intel_hdmi21_tx_io.h")
set(header_files ${header_files} "intel_hdmi21_tx_cvo_io.h")
set(header_files ${header_files} "../intel_hdmi21_tx/inc/intel_hdmi21_tx.h")
set(header_files ${header_files} "../intel_hdmi21_tx/inc/intel_hdmi21_tx_regs.h")
set(header_files ${header_files} "../intel_hdmi21_tx/inc/intel_hdmi21_tx_cvo.h")
set(header_files ${header_files} "../intel_hdmi21_tx/inc/intel_hdmi21_tx_cvo_regs.h")
set(header_files ${header_files} "../intel_hdmi21_tx/inc/intel_hdmi21_tx_edid.h")
set(header_files ${header_files} "../../intel-hdmi21-common/inc/intel_hdmi21_common_return_types.h")

# Source files
set(source_files ${source_files} "../intel_hdmi21_tx/src/intel_hdmi21_tx.c")
set(source_files ${source_files} "../intel_hdmi21_tx/src/intel_hdmi21_tx_cvo.c")
set(source_files ${source_files} "../intel_hdmi21_tx/src/intel_hdmi21_tx_edid.c")

set(all_files ${header_files} ${source_files})

# Target
add_library(HapiIntelHdmi21Tx STATIC ${all_files})

target_include_directories(HapiIntelHdmi21Tx PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(HapiIntelHdmi21Tx PUBLIC "../../intel-hdmi21-common/inc")
target_include_directories(HapiIntelHdmi21Tx PUBLIC "../intel_hdmi21_tx/inc")
target_include_directories(HapiIntelHdmi21Tx PUBLIC "../intel_hdmi21_tx_phy/inc")
target_link_libraries(HapiIntelHdmi21Tx HapiCore HapiIntelHdmi21Common)

target_compile_definitions(HapiIntelHdmi21Tx PRIVATE "${common_compile_definitions}")
target_compile_definitions(HapiIntelHdmi21Tx PRIVATE "HAPI")
target_compile_options(HapiIntelHdmi21Tx PRIVATE "${common_compile_options}")

include(cmake/cpack.cmake OPTIONAL)

## HapiIntelHdmi21PhysicalTx #################################################
project(HapiIntelHdmi21PhysicalTx)
set(header_files "")
set(source_files "")

# Header files
set(header_files ${header_files} "HapiIntelHdmi21TxPhy.h")
set(header_files ${header_files} "intel_hdmi21_tx_phy_io.h")
set(header_files ${header_files} "../intel_hdmi21_tx_phy/inc/intel_hdmi21_tx_phy.h")
set(header_files ${header_files} "../../intel-hdmi21-common/inc/intel_hdmi21_common_return_types.h")

# Source files
set(source_files ${source_files} "../intel_hdmi21_tx_phy/src/intel_hdmi21_tx_phy.c")

set(all_files ${header_files} ${source_files})

# Target
add_library(HapiIntelHdmi21PhysicalTx STATIC ${all_files})

target_include_directories(HapiIntelHdmi21PhysicalTx PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(HapiIntelHdmi21PhysicalTx PUBLIC "../../intel-hdmi21-common/inc")
target_include_directories(HapiIntelHdmi21PhysicalTx PUBLIC "../intel_hdmi21_tx/inc")
target_include_directories(HapiIntelHdmi21PhysicalTx PUBLIC "../intel_hdmi21_tx_phy/inc")
target_link_libraries(HapiIntelHdmi21PhysicalTx HapiCore HapiIntelHdmi21Common)

target_compile_definitions(HapiIntelHdmi21PhysicalTx PRIVATE "${common_compile_definitions}")
target_compile_definitions(HapiIntelHdmi21PhysicalTx PRIVATE "HAPI")
target_compile_options(HapiIntelHdmi21PhysicalTx PRIVATE "${common_compile_options}")


include(cmake/cpack.cmake OPTIONAL)
