# *******************************************************************************
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided to
# you ("License"). This code and the related documents are provided as is, with no
# express or implied warranties other than those that are expressly stated in the 
# License.
# *******************************************************************************

## HapiIntelHdmi21Common: Common Headers Delivery ################################
project(HapiIntelHdmi21Common)
set(header_files "")
set(source_files "")

set(header_files ${header_files} "../inc/intel_hdmi21_common_return_types.h")
set(header_files ${header_files} "../inc/intel_hdmi21_common_video_types.h")
set(header_files ${header_files} "../inc/intel_hdmi21_common_infoframe_types.h")
set(header_files ${header_files} "../inc/intel_hdmi21_common_scdc_regs.h")
set(header_files ${header_files} "../inc/intel_hdmi21_common_i2c.h")
set(header_files ${header_files} "../inc/intel_hdmi21_common_i2c_regs.h")
set(header_files ${header_files} "intel_hdmi21_common_i2c_io.h")
set(header_files ${header_files} "HapiIntelHdmi21I2cCommon.h")

# Source files
set(source_files ${source_files} "../src/intel_hdmi21_common_i2c.c")

set(all_files ${header_files} ${source_files})

# Target
add_library(HapiIntelHdmi21Common STATIC ${all_files})

target_include_directories(HapiIntelHdmi21Common PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(HapiIntelHdmi21Common PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../inc")

target_link_libraries(HapiIntelHdmi21Common HapiCore)

target_compile_definitions(HapiIntelHdmi21Common PRIVATE "${common_compile_definitions}")
target_compile_definitions(HapiIntelHdmi21Common PRIVATE "HAPI")
target_compile_options(HapiIntelHdmi21Common PRIVATE "${common_compile_options}")

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/cpack.cmake OPTIONAL)


