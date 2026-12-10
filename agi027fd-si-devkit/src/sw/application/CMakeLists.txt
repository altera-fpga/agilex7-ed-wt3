# *******************************************************************************
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided to
# you ("License"). This code and the related documents are provided as is, with no
# express or implied warranties other than those that are expressly stated in the 
# License.
# *******************************************************************************

cmake_minimum_required(VERSION 3.12.0 FATAL_ERROR)
cmake_policy(SET CMP0079 NEW)
project(WarpDemo)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_FLAGS_DEBUG   "-g -O0 -pipe -Wno-psabi")
set(CMAKE_C_FLAGS_DEBUG     "-g -O0 -pipe -Wno-psabi")
set(CMAKE_CXX_FLAGS_RELEASE "-g0 -O3 -flto=auto -funroll-all-loops -fpeel-loops -ftracer -ftree-vectorize -pie -fPIE -fPIC -fstack-protector-all -fstack-protector-strong -D_FORTIFY_SOURCE=2 -pipe -Wformat -Wformat-security -Werror=format-security -fstack-clash-protection -feliminate-unused-debug-types -Wno-psabi")
set(CMAKE_C_FLAGS_RELEASE   "-g0 -O3 -flto=auto -funroll-all-loops -fpeel-loops -ftracer -ftree-vectorize -pie -fPIE -fPIC -fstack-protector-all -fstack-protector-strong -D_FORTIFY_SOURCE=2 -pipe -Wformat -Wformat-security -Werror=format-security -fstack-clash-protection -feliminate-unused-debug-types -Wno-psabi")

option(ENABLE_FISHEYE_CONTROLS "Enable fisheye controls in warp full UI" OFF)

# Header files
set(header_files "")
set(header_files ${header_files} WarpDemo.h)
set(header_files ${header_files} Wt3Pipeline.h)
set(header_files ${header_files} Wt3UiControls.h)
set(header_files ${header_files} Logging.h)

# Source files
set(source_files "")
set(source_files ${source_files} WarpDemo.cpp)
set(source_files ${source_files} Wt3Pipeline.cpp)
set(source_files ${source_files} Wt3UiControls.cpp)
set(source_files ${source_files} Logging.cpp)

set(all_files ${header_files} ${source_files})

# Targets
add_executable(${PROJECT_NAME} ${all_files})

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(${PROJECT_NAME} PRIVATE
            -fmacro-prefix-map=${CMAKE_SOURCE_DIR}/=
            -fmacro-prefix-map=${CMAKE_BINARY_DIR}/=build/
            -ffile-prefix-map=${CMAKE_SOURCE_DIR}/=
            -ffile-prefix-map=${CMAKE_BINARY_DIR}/=build/
        )
    endif()
endif()

set(PYTHON_FILE_PACKER ON CACHE BOOL "Use application toolkit pyhton FilePacker" FORCE)

# Subdirectories
add_subdirectory(application-toolkit)
add_subdirectory(hapi/hapi-core-common)
add_subdirectory(hapi/hapi-core-ocs-uio)
add_subdirectory(hapi/intel-vvp-sw-common/sw/hapi)
add_subdirectory(hapi/intel-vvp-3d-lut/sw/hapi)
add_subdirectory(hapi/intel-vvp-tone-mapping/sw/hapi)
add_subdirectory(hapi/intel-vvp-warp/sw/hapi)
add_subdirectory(hapi/intel-vvp-crs/sw/hapi)
add_subdirectory(hapi/intel-vvp-csc/sw/hapi)
add_subdirectory(hapi/intel-vvp-mixer/sw/hapi)
add_subdirectory(hapi/intel-vvp-tpg/sw/hapi)
add_subdirectory(hapi/intel-hdmi21/intel-hdmi21-common/hapi)
add_subdirectory(hapi/intel-hdmi21/intel-hdmi21-rx/hapi)
add_subdirectory(hapi/intel-hdmi21/intel-hdmi21-tx/hapi)
add_subdirectory(hapi/intel-vvp-protocol-converter/sw/hapi)
add_subdirectory(hapi/intel-pio/sw/hapi)

add_subdirectory(hapi-ui/hapi-ui-warp-full)
add_subdirectory(hapi-ui/hapi-ui-3d-lut)
add_subdirectory(hapi-ui/hapi-ui-tone-mapping)

add_subdirectory(sw-api/warp-adapter)
add_subdirectory(sw-api/sw-utils)
add_subdirectory(sw-api/video-common)
add_subdirectory(sw-api/3d-lut)
add_subdirectory(sw-api/csc)
add_subdirectory(sw-api/crs)
add_subdirectory(sw-api/tpg)
add_subdirectory(sw-api/mixer)
add_subdirectory(sw-api/hdmi21-i2c-si5391)
add_subdirectory(sw-api/hdmi-redriver)
add_subdirectory(sw-api/hdmi21-rx)
add_subdirectory(sw-api/hdmi21-tx)
add_subdirectory(sw-api/protocol-converter)

# Link libraries
target_link_libraries(${PROJECT_NAME} ApplicationToolkit)
target_link_libraries(${PROJECT_NAME} HapiCoreOCS)
target_link_libraries(${PROJECT_NAME} HapiIntelVvp3dLut)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpWarp)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpToneMapping)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpSwCommon)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpTpg)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpCsc)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpCrs)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpMixer)
target_link_libraries(${PROJECT_NAME} HapiIntelHdmi21Common)
target_link_libraries(${PROJECT_NAME} HapiIntelHdmi21Tx)
target_link_libraries(${PROJECT_NAME} HapiIntelHdmi21Rx)
target_link_libraries(${PROJECT_NAME} HapiIntelVvpProtocolConverter)
target_link_libraries(${PROJECT_NAME} HapiIntelPio)

target_link_libraries(${PROJECT_NAME} HapiUi3dLut)
target_link_libraries(${PROJECT_NAME} HapiUiToneMapping)
target_link_libraries(${PROJECT_NAME} HapiUiWarpFull)

target_link_libraries(${PROJECT_NAME} SwApi3dLut)
target_link_libraries(${PROJECT_NAME} SwApiUtils)
target_link_libraries(${PROJECT_NAME} SwApiVideoCommon)
target_link_libraries(${PROJECT_NAME} SwApiWarpAdapter)
target_link_libraries(${PROJECT_NAME} SwApiCrs)
target_link_libraries(${PROJECT_NAME} SwApiCsc)
target_link_libraries(${PROJECT_NAME} SwApiMixer)
target_link_libraries(${PROJECT_NAME} SwApiTpg)
target_link_libraries(${PROJECT_NAME} SwApiHdmi21I2cSi5391)
target_link_libraries(${PROJECT_NAME} SwApiHdmiRedriver)
target_link_libraries(${PROJECT_NAME} SwApiHdmi21Rx)
target_link_libraries(${PROJECT_NAME} SwApiHdmi21Tx)
target_link_libraries(${PROJECT_NAME} SwApiProtocolConverter)


include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/cpack.cmake OPTIONAL)