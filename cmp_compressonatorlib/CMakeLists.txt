cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE CMP_SRCS
    # Lossy Compression
    "ati/*.h"
    "ati/*.cpp"
    "ati/*.c"
    "bc6h/*.h"
    "bc6h/*.cpp"
    "bc7/*.h"
    "bc7/*.cpp"
    "block/*.h"
    "block/*.cpp"
    "buffer/*.h"
    "buffer/*.cpp"
    "dxt/*.h"
    "dxt/*.cpp"
    "dxtc/*.h"
    "dxtc/*.cpp"
    "dxtc/*.c"

    # Common 
    "common/*.h"
    "common/*.cpp"
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/*.h
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/*.cpp
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/half/*.h
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/half/*.cpp
    ${PROJECT_SOURCE_DIR}/common/atiformats.cpp
    ${PROJECT_SOURCE_DIR}/common/atiformats.h
    ${PROJECT_SOURCE_DIR}/common/format_conversion.h
    ${PROJECT_SOURCE_DIR}/common/format_conversion.cpp
    ${PROJECT_SOURCE_DIR}/common/codec_common.h
    ${PROJECT_SOURCE_DIR}/common/codec_common.cpp
    ${PROJECT_SOURCE_DIR}/common/texture_utils.h
    ${PROJECT_SOURCE_DIR}/common/texture_utils.cpp
)

if (OPTION_BUILD_ASTC)
    file(GLOB_RECURSE CMP_ASTC_SRCS
        "astc/*.h"
        "astc/*.cpp"
        "astc/arm/*.h"
        "astc/arm/*.cpp"
        )
    list(APPEND CMP_SRCS ${CMP_ASTC_SRCS})
endif()

if (OPTION_BUILD_BROTLIG)
    file(GLOB_RECURSE CMP_BRLG_SRCS
        "brotlig/*.h"
        "brotlig/*.cpp"
    )
    list(APPEND CMP_SRCS ${CMP_BRLG_SRCS})
endif()

add_library(CMP_Compressonator 
    STATIC  
    version.h
    common.h
    compress.cpp
    compressonator.h
    compressonator.cpp
    ${CMP_SRCS}
)

target_include_directories(CMP_Compressonator
    PUBLIC
    ./
    # Lossy Compression
    ati
    bc6h
    bc7
    block
    buffer
    dxt
    dxtc

    # Common
    common
    ${PROJECT_SOURCE_DIR}/cmp_framework/common
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/half
    ${PROJECT_SOURCE_DIR}/common
    ${PROJECT_SOURCE_DIR}/cmp_math
)

# TODO: More libraries should be linked like this when building so that we don't have to constantly repeat source file includes
# Not just for CMP_Compressonator, do the same for the Framework and all other libraries
target_link_libraries(CMP_Compressonator PUBLIC CMP_Core)
