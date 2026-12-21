cmake_minimum_required(VERSION 3.15)

project("LibertyRecompLib" LANGUAGES C CXX)

# =============================================================================
# Opciones
# =============================================================================
option(LIBERTY_USE_SIMDE       "Traducir intrinsecos SSE/AVX con SIMDe (header-only)" ON)
option(LIBERTY_FORCE_SIMDE_SHIM "Forzar el shim de SIMDe aunque el destino no sea ARM" OFF)
option(LIBERTY_LINK_REX        "Enlazar con rexcore/rexruntime/rexkernel si existen como targets" ON)
set(LIBERTY_SIMDE_DIR "" CACHE PATH
    "Carpeta que contiene simde/x86/sse2.h (SIMDe header-only)")

# =============================================================================
# Deteccion de destino ARM
# =============================================================================
set(LIBERTY_TARGET_ARM OFF)
if(CMAKE_GENERATOR_PLATFORM STREQUAL "ARM"
   OR CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^ARM"
   OR CMAKE_SYSTEM_PROCESSOR MATCHES "^(ARM|arm|aarch64|AARCH64)")
    set(LIBERTY_TARGET_ARM ON)
endif()

# =============================================================================
# Opciones de compilacion globales
# =============================================================================
if(NOT MSVC)
    add_compile_options(-fno-strict-aliasing)
endif()

if(MSVC)
    add_compile_options(/fp:strict /bigobj /MP /Gy)

    # /O2 es incompatible con /RTC1 (error D8016) y /Od/Ob0 en Debug.
    foreach(_lang C CXX)
        string(REGEX REPLACE "/RTC[1csu]+" "" CMAKE_${_lang}_FLAGS_DEBUG "${CMAKE_${_lang}_FLAGS_DEBUG}")
        string(REGEX REPLACE "/JMC"        "" CMAKE_${_lang}_FLAGS_DEBUG "${CMAKE_${_lang}_FLAGS_DEBUG}")
    endforeach()

    add_compile_definitions(
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        _CRT_SECURE_NO_WARNINGS
        _WIN32_WINNT=0x0603   # Windows 8.1
        WINVER=0x0603
    )

    # Windows 8.1 SDK: habilita la API de escritorio (Win32) al compilar para ARM.
    if(LIBERTY_TARGET_ARM)
        add_compile_definitions(_ARM_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1)
    endif()
else()
    add_compile_options(-ffp-model=strict)
endif()

# macOS necesita _XOPEN_SOURCE para ucontext (fibers) usado por rex/thread/fiber.h
if(APPLE)
    add_compile_definitions(_XOPEN_SOURCE=600 _DARWIN_C_SOURCE)
endif()

# =============================================================================
# Fuentes PPC recompiladas
#   1) RexGlue: glue/rexglue-sdk-main/gta4-recomp/generated/sources.cmake
#   2) Respaldo: LibertyRecompLib/ppc/*.cpp
# =============================================================================
set(REXGLUE_GTA4_RECOMP "${CMAKE_CURRENT_SOURCE_DIR}/../glue/rexglue-sdk-main/gta4-recomp")
set(LIBERTY_RECOMP_PPC_RECOMPILED_SOURCES "")
set(LIBERTY_PPC_SOURCE_ORIGIN "none")

if(EXISTS "${REXGLUE_GTA4_RECOMP}/generated/sources.cmake")
    include("${REXGLUE_GTA4_RECOMP}/generated/sources.cmake")
    set(LIBERTY_RECOMP_PPC_RECOMPILED_SOURCES ${GENERATED_SOURCES})
    set(LIBERTY_PPC_SOURCE_ORIGIN "RexGlue (generated/sources.cmake)")
endif()

if(NOT LIBERTY_RECOMP_PPC_RECOMPILED_SOURCES)
    file(GLOB_RECURSE LIBERTY_LEGACY_PPC_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/ppc/*.cpp")
    if(LIBERTY_LEGACY_PPC_SOURCES)
        set(LIBERTY_RECOMP_PPC_RECOMPILED_SOURCES ${LIBERTY_LEGACY_PPC_SOURCES})
        set(LIBERTY_PPC_SOURCE_ORIGIN "respaldo LibertyRecompLib/ppc/*.cpp")
        message(WARNING "LibertyRecompLib: glue/rexglue-sdk-main no esta poblado; "
                        "usando el respaldo ppc/*.cpp")
    else()
        message(FATAL_ERROR "LibertyRecompLib: no se encontraron fuentes PPC. "
                            "Faltan ${REXGLUE_GTA4_RECOMP}/generated/sources.cmake "
                            "y ${CMAKE_CURRENT_SOURCE_DIR}/ppc/*.cpp")
    endif()
endif()
message(STATUS "LibertyRecompLib: fuentes PPC desde ${LIBERTY_PPC_SOURCE_ORIGIN}")

# =============================================================================
# Biblioteca
# =============================================================================
add_library(LibertyRecompLib
    ${LIBERTY_RECOMP_PPC_RECOMPILED_SOURCES}
    "shader/shader_cache.h"
    "shader/shader_cache.cpp"
    "shader/postprocess_cache.h"
    "shader/postprocess_cache.cpp"
)

target_include_directories(LibertyRecompLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Optimizacion especifica para el codigo PPC recompilado (rendimiento en ARMv7)
if(MSVC)
    set_source_files_properties(${LIBERTY_RECOMP_PPC_RECOMPILED_SOURCES}
        PROPERTIES COMPILE_OPTIONS "/O2;/Oi")
endif()

# Cabeceras de RexGlue para el codigo PPC generado (solo si existen)
if(EXISTS "${REXGLUE_GTA4_RECOMP}")
    target_include_directories(LibertyRecompLib PRIVATE
        "${REXGLUE_GTA4_RECOMP}"
        "${REXGLUE_GTA4_RECOMP}/generated"
    )
endif()

# Cabeceras opcionales para ppc_context.h (necesario solo con el respaldo legacy,
# p. ej. -DLIBERTY_PPC_CONTEXT_INCLUDE_DIR=<carpeta con ppc_context.h>)
set(LIBERTY_PPC_CONTEXT_INCLUDE_DIR "" CACHE PATH "Carpeta con ppc_context.h (opcional)")
if(LIBERTY_PPC_CONTEXT_INCLUDE_DIR AND EXISTS "${LIBERTY_PPC_CONTEXT_INCLUDE_DIR}")
    target_include_directories(LibertyRecompLib PRIVATE "${LIBERTY_PPC_CONTEXT_INCLUDE_DIR}")
endif()

# =============================================================================
# SIMDe: SSE/AVX -> ARM NEON (header-only)
# =============================================================================
if(LIBERTY_USE_SIMDE)
    set(_simde_candidates
        "${LIBERTY_SIMDE_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/simde"
        "${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty/simde"
    )
    set(_simde_found "")
    foreach(_dir IN LISTS _simde_candidates)
        if(_dir AND EXISTS "${_dir}/simde/x86/sse2.h")
            set(_simde_found "${_dir}")
            break()
        endif()
    endforeach()

    if(NOT _simde_found)
        message(FATAL_ERROR "SIMDe no encontrado. Usa -DLIBERTY_SIMDE_DIR=<carpeta que contiene simde/x86/sse2.h> "
                            "o desactiva con -DLIBERTY_USE_SIMDE=OFF")
    endif()
    message(STATUS "LibertyRecompLib: SIMDe en ${_simde_found}")

    target_include_directories(LibertyRecompLib PRIVATE "${_simde_found}")
    target_compile_definitions(LibertyRecompLib PUBLIC SIMDE_ENABLE_NATIVE_ALIASES)

    # En ARM (o si se fuerza), se antepone un directorio "shim" para que
    # #include <immintrin.h>, <emmintrin.h>, etc. resuelvan a SIMDe en lugar
    # de fallar (MSVC ARM no trae esas cabeceras x86).
    if(LIBERTY_TARGET_ARM OR LIBERTY_FORCE_SIMDE_SHIM)
        set(_shim_dir "${CMAKE_CURRENT_BINARY_DIR}/simde_shim")
        file(MAKE_DIRECTORY "${_shim_dir}")
        set(_shim_body
"#pragma once
#ifndef SIMDE_ENABLE_NATIVE_ALIASES
#define SIMDE_ENABLE_NATIVE_ALIASES
#endif
#include <simde/x86/avx2.h>
")
        foreach(_hdr immintrin xmmintrin emmintrin pmmintrin tmmintrin smmintrin nmmintrin)
            file(WRITE "${_shim_dir}/${_hdr}.h" "${_shim_body}")
        endforeach()
        target_include_directories(LibertyRecompLib BEFORE PRIVATE "${_shim_dir}")
    endif()
endif()

# =============================================================================
# RexGlue (opcional): solo se enlaza si los targets existen
# =============================================================================
if(LIBERTY_LINK_REX)
    foreach(_rex_target rexcore rexruntime rexkernel)
        if(TARGET ${_rex_target})
            target_link_libraries(LibertyRecompLib PRIVATE ${_rex_target})
        endif()
    endforeach()
endif()

target_include_directories(LibertyRecompLib PUBLIC "${CMAKE_SOURCE_DIR}/glue/rexglue-sdk-main/include" "${CMAKE_SOURCE_DIR}/thirdparty/fmt/include")


target_include_directories(LibertyRecompLib PUBLIC
    "${CMAKE_SOURCE_DIR}/thirdparty/spdlog/include"
    "${CMAKE_SOURCE_DIR}/thirdparty/xxHash"
    "${CMAKE_SOURCE_DIR}/thirdparty/tomlplusplus/include"
)
target_compile_options(LibertyRecompLib PUBLIC /utf-8 /EHsc /Zc:preprocessor)

target_compile_definitions(LibertyRecompLib PUBLIC SIMDE_NO_ALIGN_AS=1 )



target_compile_options(LibertyRecompLib PRIVATE /FI"${CMAKE_CURRENT_SOURCE_DIR}/msvc_arm32_compat.h")


 (https://github.com)
# [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
