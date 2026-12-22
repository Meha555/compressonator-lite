cmake_minimum_required(VERSION 3.10)

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _cmp_system_processor)
if(NOT _cmp_system_processor MATCHES "^(amd64|x86_64|i[3-6]86|x86)$")
    message(FATAL_ERROR "CMP_Core SIMD kernels currently require x86/x86_64, got '${CMAKE_SYSTEM_PROCESSOR}'")
endif()

# 按编译器前端选择 SIMD 参数：MSVC 使用 /arch，Clang/GCC 使用 GNU 参数。
function(cmp_core_set_simd_options target _msvc_option _gnu_option)
    set(_cmp_option "")
    if(MSVC AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        set(_cmp_option "${_msvc_option}")
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|IntelLLVM")
        set(_cmp_option "${_gnu_option}")
    else()
        message(FATAL_ERROR "Unsupported CMP_Core compiler '${CMAKE_CXX_COMPILER_ID}'")
    endif()
    if(NOT _cmp_option STREQUAL "")
        target_compile_options(${target} PRIVATE "${_cmp_option}")
    endif()
endfunction()

add_library(CMP_Core STATIC)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|IntelLLVM")
    target_compile_options(CMP_Core PRIVATE -msse4.1)
endif()

target_sources(CMP_Core
    PRIVATE
    shaders/bc1_encode_kernel.h
    shaders/bc1_common_kernel.h
    shaders/bc1_encode_kernel.cpp
    shaders/bc2_encode_kernel.h
    shaders/bc2_encode_kernel.cpp
    shaders/bc3_encode_kernel.h
    shaders/bc3_encode_kernel.cpp
    shaders/bc4_encode_kernel.h
    shaders/bc4_encode_kernel.cpp
    shaders/bc5_encode_kernel.h
    shaders/bc5_encode_kernel.cpp
    shaders/bc6_encode_kernel.h
    shaders/bc6_encode_kernel.cpp
    shaders/bc7_encode_kernel.h
    shaders/bc7_common_encoder.h
    shaders/bc7_encode_kernel.cpp
    shaders/bcn_common_kernel.h
    shaders/bcn_common_api.h
    shaders/common_def.h

    source/cmp_core.h
    source/cmp_core.cpp
    source/cmp_math_vec4.h
    source/cmp_math_func.h

    ${PROJECT_SOURCE_DIR}/cmp_math/cpu_extensions.cpp
    ${PROJECT_SOURCE_DIR}/cmp_math/cmp_math_common.cpp
)

target_include_directories(CMP_Core
    PUBLIC
    shaders
    source
    ${PROJECT_SOURCE_DIR}/cmp_math/
)

if (UNIX)
    target_compile_definitions(CMP_Core PRIVATE _LINUX ASPM_GPU)
endif()

# Core SIMD options

# SSE
add_library(CMP_Core_SSE STATIC)
target_sources(CMP_Core_SSE PRIVATE source/core_simd_sse.cpp)
target_include_directories(CMP_Core_SSE PRIVATE source shaders)

cmp_core_set_simd_options(CMP_Core_SSE "" -msse4.2)

# AVX
add_library(CMP_Core_AVX STATIC)
target_sources(CMP_Core_AVX PRIVATE source/core_simd_avx.cpp)
target_include_directories(CMP_Core_AVX PRIVATE source shaders)

cmp_core_set_simd_options(CMP_Core_AVX /arch:AVX2 -mavx2)

# AVX-512
add_library(CMP_Core_AVX512 STATIC)
target_sources(CMP_Core_AVX512 PRIVATE source/core_simd_avx512.cpp)
target_include_directories(CMP_Core_AVX512 PRIVATE source shaders)

cmp_core_set_simd_options(CMP_Core_AVX512 /arch:AVX-512 -mavx512f)

# Link SIMD libraries to CMP_Core
target_link_libraries(CMP_Core PRIVATE CMP_Core_SSE CMP_Core_AVX CMP_Core_AVX512)
