cmake_minimum_required(VERSION 3.10)

add_library(CMP_Framework STATIC "")


if(CMP_HOST_WINDOWS)
    target_compile_definitions(CMP_Framework PUBLIC
        -DCMP_USE_XMMINTRIN
    )
endif()

file(GLOB_RECURSE HALF_SRC
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/half/*.h
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/half/*.cpp
)

file(GLOB_RECURSE CMP_FRAMEWORK_SRC
    ${PROJECT_SOURCE_DIR}/cmp_framework/*.h
    ${PROJECT_SOURCE_DIR}/cmp_framework/*.cpp
)

file(GLOB_RECURSE CMP_FRAMEWORK_COMMON_SRC
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/*.h
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/*.cpp
)

target_sources(CMP_Framework
    PRIVATE
    ${HALF_SRC}
    ${CMP_FRAMEWORK_SRC}
    ${CMP_FRAMEWORK_COMMON_SRC}
    
    # CMP_Math
    ${PROJECT_SOURCE_DIR}/cmp_math/cmp_math_common.h
    ${PROJECT_SOURCE_DIR}/cmp_math/cmp_math_common.cpp
    ${PROJECT_SOURCE_DIR}/cmp_math/cpu_extensions.h
    ${PROJECT_SOURCE_DIR}/cmp_math/cpu_extensions.cpp
    
    # CMP_COMMON
    ${PROJECT_SOURCE_DIR}/common/atiformats.h
    ${PROJECT_SOURCE_DIR}/common/atiformats.cpp
    ${PROJECT_SOURCE_DIR}/common/pluginbase.h
    ${PROJECT_SOURCE_DIR}/common/plugininterface.h
    ${PROJECT_SOURCE_DIR}/common/pluginmanager.h
    ${PROJECT_SOURCE_DIR}/common/pluginmanager.cpp
    ${PROJECT_SOURCE_DIR}/common/utilfuncs.h
    ${PROJECT_SOURCE_DIR}/common/utilfuncs.cpp
    ${PROJECT_SOURCE_DIR}/common/format_conversion.h
    ${PROJECT_SOURCE_DIR}/common/format_conversion.cpp
    ${PROJECT_SOURCE_DIR}/common/codec_common.h
    ${PROJECT_SOURCE_DIR}/common/codec_common.cpp
    ${PROJECT_SOURCE_DIR}/common/texture_utils.h
    ${PROJECT_SOURCE_DIR}/common/texture_utils.cpp

    # CMP_SDK Lossy Compression
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bcn.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bcn.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc1/bc1.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc1/bc1.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc2/bc2.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc2/bc2.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc3/bc3.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc3/bc3.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc4/bc4.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc4/bc4.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc5/bc5.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc5/bc5.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc6/bc6h.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc6/bc6h.cpp
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc7/bc7.h
    ${PROJECT_SOURCE_DIR}/ccmp_sdk/bc7/bc7.cpp
)


if (OPTION_CMP_APC)
    target_sources(CMP_Framework
        PRIVATE
        # Extra 
        ${PROJECT_SOURCE_DIR}/applications/_plugins/ccmp_sdk/apc/apc.h
        ${PROJECT_SOURCE_DIR}/applications/_plugins/ccmp_sdk/apc/apc.cpp
    )
endif()

target_include_directories(CMP_Framework
    PUBLIC
    ./
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/half
    ${PROJECT_SOURCE_DIR}/cmp_framework/common/
    ${PROJECT_SOURCE_DIR}/cmp_compressonatorlib
    ${PROJECT_SOURCE_DIR}/cmp_compressonatorlib/buffer
    ${PROJECT_SOURCE_DIR}/ccmp_sdk
    ${PROJECT_SOURCE_DIR}/common
    ${PROJECT_SOURCE_DIR}/cmp_math
    ${PROJECT_SOURCE_DIR}/external/stb
)

if (UNIX)
    target_compile_definitions(CMP_Framework PUBLIC _LINUX)
endif()

target_link_libraries(CMP_Framework PUBLIC CMP_Core)
