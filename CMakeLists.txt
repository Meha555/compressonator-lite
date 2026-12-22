cmake_minimum_required(VERSION 3.10)

if (NOT CMP_VERSION_MAJOR)
    set(CMP_VERSION_MAJOR 4)
endif()

if (NOT CMP_VERSION_MINOR)
    set(CMP_VERSION_MINOR 5)
endif()

if (NOT CMP_VERSION_BUILD_NUMBER)
    set(CMP_VERSION_BUILD_NUMBER 0)
endif()

project(Compressonator VERSION ${CMP_VERSION_MAJOR}.${CMP_VERSION_MINOR})

option(CMP_BUILD_CORE "Build the standalone BCn block codec core" ON)
option(CMP_BUILD_FRAMEWORK "Build the Compressonator framework layer" ON)
option(CMP_BUILD_SDK "Build the Compressonator SDK library" ON)

if(WIN32)
    set(CMP_HOST_WINDOWS TRUE)
endif()

if (CMP_BUILD_CORE)
    add_subdirectory(cmp_core)
endif()

if (CMP_BUILD_FRAMEWORK)
    add_subdirectory(cmp_framework)
endif()

if (CMP_BUILD_SDK)
    add_subdirectory(cmp_compressonatorlib)
endif()
