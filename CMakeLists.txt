cmake_minimum_required(VERSION 3.24)

set(LIBERTY_RECOMP_THIRDPARTY_ROOT "${CMAKE_SOURCE_DIR}/thirdparty")
set(LIBERTY_RECOMP_TOOLS_ROOT "${CMAKE_SOURCE_DIR}/tools")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project("LibertyRecomp-WinRT" LANGUAGES C CXX)

option(LIBERTY_RECOMP_WINRT "Build for Windows 8.1 RT (ARM32)" ON)
option(USE_REXGLUE_RUNTIME "Use RexGlue SDK for runtime infrastructure" OFF)
set(LIBERTY_RECOMP_TARGET_PLATFORM "winrt" CACHE STRING "Target platform")

add_compile_definitions(
    LIBERTY_RECOMP_WINRT
    FMT_USE_CONSTEVAL=0
    _ARM_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1
    _WIN32_WINNT=0x0603
    WINVER=0x0603
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(_DEBUG)
endif()

# Helpers opcionales de third_party (si existen en el arbol)
set(THIRDPARTY_ROOT "${CMAKE_SOURCE_DIR}/third_party")
if(EXISTS "${THIRDPARTY_ROOT}/disasm/CMakeLists.txt" AND NOT TARGET disasm)
    add_subdirectory("${THIRDPARTY_ROOT}/disasm" "${CMAKE_BINARY_DIR}/_xbox_disasm")
endif()
if(EXISTS "${THIRDPARTY_ROOT}/xbox_support/CMakeLists.txt" AND NOT TARGET xbox_support)
    add_subdirectory("${THIRDPARTY_ROOT}/xbox_support" "${CMAKE_BINARY_DIR}/_xbox_support")
endif()

# Subproyectos principales
add_subdirectory("LibertyRecompLib")
add_subdirectory("LibertyRecomp")
# [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
