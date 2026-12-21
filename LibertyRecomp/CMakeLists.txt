include_directories(
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/gpu/plume"
    "${CMAKE_CURRENT_SOURCE_DIR}/hid"
    "${CMAKE_SOURCE_DIR}/thirdparty/imgui"
    "${CMAKE_SOURCE_DIR}/thirdparty/imgui/backends"
    "${CMAKE_SOURCE_DIR}/thirdparty/zlib"
    "${CMAKE_SOURCE_DIR}/thirdparty/winrt_stubs"
    "${CMAKE_SOURCE_DIR}/glue/rexglue-sdk-main/gta4-recomp/generated"
)
project("LibertyRecomp")

# =============================================================================
# LibertyRecomp Ã¢â‚¬â€ target LIBERTY_RECOMP_WINRT
#   Windows 8.1 RT Ã‚Â· ARM32 Ã‚Â· MSVC Ã‚Â· Windows 8.1 SDK
#   GrÃƒÂ¡ficos: D3D11 Feature Level 9_1 / 9_3 (shaders vÃƒÂ­a fxc.exe)
#   Input/UI: Win32 + XInput + imgui_impl_win32 / imgui_impl_dx11
#   Sin SDL3, vcpkg, CURL, GNS, NFD, FFmpeg, discord-rpc, DXC ni msdf-atlas-gen
# =============================================================================

if (NOT WIN32)
    message(FATAL_ERROR "LibertyRecomp (LIBERTY_RECOMP_WINRT) solo se puede compilar para Windows.")
endif()

set(LIBERTY_RECOMP_WINRT TRUE)

if (NOT CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

# Ã¢â€â‚¬Ã¢â€â‚¬ Opciones de grÃƒÂ¡ficos (D3D11 mÃƒÂ­nimo, D3D12 apagado) Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬
set(LIBERTY_RECOMP_D3D12 OFF CACHE BOOL "Add D3D12 support for rendering" FORCE)
set(LIBERTY_RECOMP_D3D11_FEATURE_LEVEL "9_1" CACHE STRING
    "Perfil de shaders fxc: vs_4_0_level_<X> / ps_4_0_level_<X>")
set_property(CACHE LIBERTY_RECOMP_D3D11_FEATURE_LEVEL PROPERTY STRINGS "9_1" "9_2" "9_3")

# Ã¢â€â‚¬Ã¢â€â‚¬ Python (solo para regenerar los .c de recursos; ver BIN2C) Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬
find_package(Python3 COMPONENTS Interpreter QUIET)
if (Python3_Interpreter_FOUND)
    set(LIBERTY_PYTHON_EXECUTABLE "${Python3_EXECUTABLE}")
else()
    set(LIBERTY_PYTHON_EXECUTABLE "python")
endif()

function(BIN2C)
    cmake_parse_arguments(BIN2C_ARGS "" "TARGET_OBJ;SOURCE_FILE;DEST_FILE;ARRAY_NAME;COMPRESSION_TYPE" "" ${ARGN})

    if(NOT BIN2C_ARGS_TARGET_OBJ)
        message(FATAL_ERROR "TARGET_OBJ not specified.")
    endif()

    if(NOT BIN2C_ARGS_SOURCE_FILE)
        message(FATAL_ERROR "SOURCE_FILE not specified.")
    endif()

    if(NOT BIN2C_ARGS_DEST_FILE)
        set(BIN2C_ARGS_DEST_FILE "${BIN2C_ARGS_SOURCE_FILE}")
    endif()

    if(NOT BIN2C_ARGS_COMPRESSION_TYPE)
        set(BIN2C_ARGS_COMPRESSION_TYPE "none")
    endif()

    # Only register the regeneration custom-command if the source .bin/.dds
    # actually exists on disk. The generated .c files are committed under
    # LibertyRecomp/res/, so builds without the external LibertyRecompResources
    # tree can still link against the pre-generated sources.
    #
    # En Windows RT (ARM32) el binario nativo file_to_c no se puede ejecutar en
    # el equipo de compilaciÃƒÂ³n, asÃƒÂ­ que siempre se usa el script Python.
    if(EXISTS "${BIN2C_ARGS_SOURCE_FILE}")
        add_custom_command(OUTPUT "${BIN2C_ARGS_DEST_FILE}.c"
            COMMAND ${LIBERTY_PYTHON_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/file_to_c.py"
                "${BIN2C_ARGS_SOURCE_FILE}" "${BIN2C_ARGS_ARRAY_NAME}" "${BIN2C_ARGS_COMPRESSION_TYPE}"
                "${BIN2C_ARGS_DEST_FILE}.c" "${BIN2C_ARGS_DEST_FILE}.h"
            DEPENDS "${BIN2C_ARGS_SOURCE_FILE}"
            BYPRODUCTS "${BIN2C_ARGS_DEST_FILE}.h"
            COMMENT "Generating binary header for ${BIN2C_ARGS_SOURCE_FILE} (Python)..."
        )
    endif()

    # If the destination .c doesn't exist either, skip this asset entirely
    # (rare Ã¢â‚¬â€ only happens for a brand-new resource that was never committed).
    if(EXISTS "${BIN2C_ARGS_DEST_FILE}.c" OR EXISTS "${BIN2C_ARGS_SOURCE_FILE}")
        set_source_files_properties(${BIN2C_ARGS_DEST_FILE}.c PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
        target_sources(${BIN2C_ARGS_TARGET_OBJ} PRIVATE ${BIN2C_ARGS_DEST_FILE}.c)
    endif()
endfunction()

# Ã¢â€â‚¬Ã¢â€â‚¬ Flags de compilador Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬
if (NOT MSVC)
    add_compile_options(
        -fno-strict-aliasing
        -Wno-switch
        -Wno-unused-function
        -Wno-unused-variable
        -Wno-unused-but-set-variable
        -Wno-void-pointer-to-int-cast
        -Wno-int-to-void-pointer-cast
        -Wno-invalid-offsetof
        -Wno-null-arithmetic
        -Wno-null-conversion
        -Wno-tautological-undefined-compare
    )
endif()

if (MSVC)
    add_compile_options(/fp:strict /MP /bigobj /utf-8 /Zc:__cplusplus)
else()
    add_compile_options(-ffp-model=strict)
endif()

add_compile_definitions(
    LIBERTY_RECOMP_WINRT
    LIBERTY_RECOMP_NO_CURL
    LIBERTY_RECOMP_NO_GNS
    LIBERTY_RECOMP_NO_NFD
    LIBERTY_RECOMP_NO_FFMPEG
    FMT_HEADER_ONLY
    _ARM_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1
    _WIN32_WINNT=0x0603
    WINVER=0x0603
    LIBERTY_RECOMP_OVERRIDES
    _DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR # Microsoft wtf?
    _CRT_SECURE_NO_WARNINGS)

set(LIBERTY_RECOMP_PRECOMPILED_HEADERS
    "stdafx.h"
)

set(LIBERTY_RECOMP_KERNEL_CXX_SOURCES
    # Remaining kernel files Ã¢â‚¬â€ thin adapters over rexglue runtime.
    # Duplicated subsystems (xam, xenon_memory, vfs, crt_init, save_system,
    # user_profile, menu_hooks, mod_overlay, game_init, game_fixes, network/
    # p2p/http/gxt/rpf/img_loader, kernel/imports, apu/) have been removed Ã¢â‚¬â€
    # rexglue provides these natively via src/kernel/{xam,xboxkrnl,crt},
    # src/filesystem, src/audio. Do NOT re-add them.
    "kernel/heap.cpp"            # thin adapter over rexglue heap
    "kernel/memory.cpp"          # thin adapter Ã¢â‚¬â€ exposes g_memory with .base
                                 #   and .Translate(guest_addr) used by patches
    "kernel/xdm.cpp"             # Liberty KernelObject table (g_kernelLock,
                                 #   LookupKernelObject...) Ã¢â‚¬â€ consumed by
                                 #   cpu/guest_thread; TODO migrate to rex
    "kernel/compat_stubs.cpp"    # no-op stubs for symbols orphaned by
                                 #   imports.cpp removal: InitKernelMainThread,
                                 #   KernelPhase_EnterRuntime, sub_821966D0_hook,
                                 #   XamNotifyEnqueueEvent
    "kernel/lod_hooks.cpp"       # LOD rendering distance tuning
    "kernel/button_prompts.cpp"  # input UI (button prompt glyphs)
    # Removed: io/texture_convert Ã¢â‚¬â€ no external callers
)

set(LIBERTY_RECOMP_LOCALE_CXX_SOURCES
    "locale/config_locale.cpp"
    "locale/locale.cpp"
    "os/diag.cpp"
)

set(LIBERTY_RECOMP_OS_CXX_SOURCES
    "os/win32/logger_win32.cpp"
    "os/win32/media_win32.cpp"
    "os/win32/process_win32.cpp"
    "os/win32/user_win32.cpp"
    "os/win32/version_win32.cpp"
    "os/discord/discord_presence.cpp"  # sin discord-rpc: queda como no-op
)

set(LIBERTY_RECOMP_CPU_CXX_SOURCES
    "cpu/guest_thread.cpp"
    "cpu/ppc_missing_stubs.cpp"
)

# GrÃƒÂ¡ficos recortados: sin upscalers (XeSS / FSR3 / DLSS), sin postprocess_aa
# ni shadow_quality.
set(LIBERTY_RECOMP_GPU_CXX_SOURCES
    "gpu/video.cpp"
    "gpu/plume/plume_d3d11.cpp"   # backend D3D11 FL9_x (reemplaza el submodulo plume)
    "gpu/gfx_state.cpp"
    "gpu/gtaiv_render_state.cpp"
    # # # # "gpu/postprocess_renderer.cpp"
    # # # # "gpu/upscaler.cpp"
    "gpu/camera_extract.cpp"
    "gpu/imgui/imgui_common.cpp"
    # # # "gpu/imgui/imgui_font_builder.cpp"
    "gpu/imgui/imgui_snapshot.cpp"
)

# APU (audio) sources Ã¢â‚¬â€ removed. rexglue handles all audio natively via
# its src/audio + src/kernel/xboxkrnl/xboxkrnl_audio*.cpp layers.
set(LIBERTY_RECOMP_APU_CXX_SOURCES)

# Macro: aÃƒÂ±ade un fuente a una lista solo si existe en disco (deja el espacio
# preparado para los backends nativos aunque todavÃƒÂ­a no estÃƒÂ©n en el ÃƒÂ¡rbol).
macro(liberty_append_if_exists LIST_VAR SRC)
    if (IS_ABSOLUTE "${SRC}")
        set(_liberty_src_abs "${SRC}")
    else()
        set(_liberty_src_abs "${CMAKE_CURRENT_SOURCE_DIR}/${SRC}")
    endif()
    if (EXISTS "${_liberty_src_abs}")
        list(APPEND ${LIST_VAR} "${SRC}")
    else()
        message(WARNING "LibertyRecomp (WinRT): falta ${SRC}; se omite del build hasta que exista.")
    endif()
endmacro()

# Input nativo: XInput (sin SDL). sdl_hid.cpp eliminado.
set(LIBERTY_RECOMP_HID_CXX_SOURCES
    "hid/hid.cpp"
    "hid/mouse_camera.cpp"
)
liberty_append_if_exists(LIBERTY_RECOMP_HID_CXX_SOURCES "hid/driver/xinput_win32_hid.cpp")

set(LIBERTY_RECOMP_PATCHES_CXX_SOURCES
    # Input (GTA IV keyboard/mouse remapping moved to the active RexGlue target.)
    "patches/gta4_motion_patches.cpp"        # GTA IV motion (PlayStation gyro/accel)

    # High-frame-rate corrections verified against GTA IV Xbox 360 PPC
    "patches/gta4_fps_camera_shake_fix.cpp"
    "patches/gta4_fps_drunk_steering_fix.cpp"
    "patches/gta4_fps_helicopter_fix.cpp"
    "patches/gta4_fps_ladder_fix.cpp"
    "patches/gta4_fps_loading_ui_fix.cpp"
    "patches/gta4_fps_pathfinding_fix.cpp"
    "patches/gta4_fps_physics_fix.cpp"
    "patches/gta4_fps_police_blip_fix.cpp"
    "patches/gta4_fps_vehicle_camera_fix.cpp"
    "patches/gta4_fps_water_force_fix.cpp"
    "patches/gta4_fps_water_particle_fix.cpp"

    # Rendering
    "patches/gta4_aspect_ratio_patches.cpp"
    "patches/postfx_hooks.cpp"               # PostFX (bloom, sun shafts)
    "patches/shader_collection_patches.cpp"  # fiCollection shader VFS mount chain
    "patches/host_gpu_init.cpp"              # host device already ready Ã¢â‚¬â€ initState=2, render gate, GPU flag
    "patches/draw_pool_watchpoint.cpp"       # WATCH: trace lifecycle of *0x831C22A4 (mgr ptr UAF investigation)
    "patches/createdevice_diag.cpp"          # DIAG: trace CreateDevice gate bail Ã¢â‚¬â€ which of 6 PPC gates returns 0?
    # Removed (interfered with rexglue):
    # "patches/grm_setup_patches.cpp"        # old vtable dispatch thunks broke shader factory init
    # "patches/scene_render_patches.cpp"     # duplicate sub_828C1228 hook
    # "patches/render_phase_patches.cpp"     # mislabeled __imp__ bypasses
    #                                        #   (SetVertexShader called as
    #                                        #   SetScissorRect per frame)
    # "patches/shader_factory_patches.cpp"   # partial DEVICE_SENTINEL trick
)

set(LIBERTY_RECOMP_UI_CXX_SOURCES
    "ui/achievement_menu.cpp"
    "ui/achievement_overlay.cpp"
    "ui/black_bar.cpp"
    "ui/button_window.cpp"
    "ui/common_menu.cpp"
    "ui/fader.cpp"
    "ui/game_window.cpp"
    "ui/imgui_utils.cpp"
    "ui/main_menu.cpp"             # Main menu launcher (GTA IV style)
    "ui/message_window_stub.cpp"   # Stub - GTA IV version needed
    "ui/options_menu_stub.cpp"     # Stub - GTA IV version needed
    "ui/installer_wizard.cpp"      # LIBERTY_RECOMP_NO_NFD desactiva los diÃƒÂ¡logos nativos
)

# update_checker.cpp eliminado: requiere CURL (LIBERTY_RECOMP_NO_CURL).
set(LIBERTY_RECOMP_INSTALL_CXX_SOURCES
    "install/auto_installer.cpp"
    "install/installer.cpp"
    "install/iso_file_system.cpp"
    "install/iso_extractor.cpp"
    "install/platform_paths.cpp"
    "install/embedded_assets.cpp"
    "install/rpf_extractor.cpp"
    "install/shader_converter.cpp"
    "install/thread_pool.cpp"
    "install/xcontent_file_system.cpp"
    "install/xbox360/stfs_parser.cpp"
    "install/xbox360/xex_patcher.cpp"
    "install/xbox360/xex_validator.cpp"
    "install/xbox360/title_update_manager.cpp"
    "install/hashes/game.cpp"
    "install/hashes/dlc_tlad.cpp"
    "install/hashes/dlc_tbogt.cpp"
    "install/hashes/title_update.cpp"
)

set(LIBERTY_RECOMP_USER_CXX_SOURCES
    "user/achievement_data.cpp"
    "user/achievement_manager.cpp"
    "user/config.cpp"
    "user/registry.cpp"
    "user/paths.cpp"
)

set(LIBERTY_RECOMP_MOD_CXX_SOURCES
    "mod/mod_loader.cpp"
)

# utils/ removed Ã¢â‚¬â€ rexglue provides rex::memory::RingBuffer + rex::stream::BitStream

# runtime/ is header-only: only rex_thread_state.h is live; rest removed.
set(LIBERTY_RECOMP_RUNTIME_CXX_SOURCES)

# Terceros locales (cÃƒÂ³digo fuente). Sin smolv ni imgui_impl_sdl3.
set(LIBERTY_RECOMP_THIRDPARTY_SOURCES
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/imgui.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/imgui_demo.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/imgui_draw.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/imgui_tables.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/imgui_widgets.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/implot/implot.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/implot/implot_demo.cpp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/implot/implot_items.cpp"
)
# Backends nativos de imgui (reemplazan imgui_impl_sdl3.cpp)
liberty_append_if_exists(LIBERTY_RECOMP_THIRDPARTY_SOURCES
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/backends/imgui_impl_win32.cpp")
liberty_append_if_exists(LIBERTY_RECOMP_THIRDPARTY_SOURCES
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui/backends/imgui_impl_dx11.cpp")

set(LIBERTY_RECOMP_THIRDPARTY_INCLUDES
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/concurrentqueue"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/ddspp"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/imgui"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/implot"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/json/include"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/magic_enum/include"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/stb"
    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/unordered_dense/include"
    "${LIBERTY_RECOMP_TOOLS_ROOT}/bc_diff"
    # Note: graine rex::* targets propagate include dirs via INTERFACE_INCLUDE_DIRECTORIES
)

set_source_files_properties(${LIBERTY_RECOMP_THIRDPARTY_SOURCES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# sdl_listener.cpp eliminado (usaba SDL_Event).
set(LIBERTY_RECOMP_CXX_SOURCES
    "app.cpp"
    "main.cpp"
    # # # "network/community_multiplayer.cpp"
    "stdafx.cpp"
    "version.cpp"
    # Removed: exports.cpp (Sonic audio stub), misc_impl.cpp (wrong-address
    # memcpy hooks), preload_executable.cpp (Windows-only, NOP elsewhere)

    ${LIBERTY_RECOMP_KERNEL_CXX_SOURCES}
    ${LIBERTY_RECOMP_LOCALE_CXX_SOURCES}
    ${LIBERTY_RECOMP_OS_CXX_SOURCES}
    ${LIBERTY_RECOMP_CPU_CXX_SOURCES}
    ${LIBERTY_RECOMP_GPU_CXX_SOURCES}
    ${LIBERTY_RECOMP_APU_CXX_SOURCES}
    ${LIBERTY_RECOMP_HID_CXX_SOURCES}
    ${LIBERTY_RECOMP_PATCHES_CXX_SOURCES}
    ${LIBERTY_RECOMP_UI_CXX_SOURCES}
    ${LIBERTY_RECOMP_INSTALL_CXX_SOURCES}
    ${LIBERTY_RECOMP_USER_CXX_SOURCES}
    ${LIBERTY_RECOMP_MOD_CXX_SOURCES}
    ${LIBERTY_RECOMP_RUNTIME_CXX_SOURCES}
    ${LIBERTY_RECOMP_THIRDPARTY_SOURCES}
)

include("version.cmake")

set(VERSION_TXT "${PROJECT_SOURCE_DIR}/res/version.txt")

# Sin CMAKE_BUILD_TYPE (generadores multi-config de Visual Studio) se asume Release.
if (CMAKE_BUILD_TYPE)
    set(LIBERTY_EFFECTIVE_BUILD_TYPE "${CMAKE_BUILD_TYPE}")
else()
    set(LIBERTY_EFFECTIVE_BUILD_TYPE "Release")
endif()

# Only show Git info and build type if not Release.
set(SHOW_GIT_INFO_AND_BUILD_TYPE 0)
if (NOT LIBERTY_EFFECTIVE_BUILD_TYPE MATCHES "Release")
    set(SHOW_GIT_INFO_AND_BUILD_TYPE 1)
endif()

GenerateVersionSources(
    OUTPUT_DIR ${PROJECT_SOURCE_DIR}
    VERSION_TXT ${VERSION_TXT}
    H_TEMPLATE "${PROJECT_SOURCE_DIR}/res/version.h.template"
    CXX_TEMPLATE "${PROJECT_SOURCE_DIR}/res/version.cpp.template"
    BUILD_TYPE ${LIBERTY_EFFECTIVE_BUILD_TYPE}
    SHOW_GIT_INFO ${SHOW_GIT_INFO_AND_BUILD_TYPE}
    SHOW_BUILD_TYPE ${SHOW_GIT_INFO_AND_BUILD_TYPE}
)

# Create binary version number for Win32 integer attributes.
CreateVersionString(
    VERSION_TXT ${VERSION_TXT}
    OUTPUT_CSV 1
    OUTPUT_VAR WIN32_VERSION_BINARY
)

# Create string version number for Win32 detailed attributes.
CreateVersionString(
    VERSION_TXT ${VERSION_TXT}
    BUILD_TYPE ${LIBERTY_EFFECTIVE_BUILD_TYPE}
    SHOW_GIT_INFO ${SHOW_GIT_INFO_AND_BUILD_TYPE}
    SHOW_BUILD_TYPE ${SHOW_GIT_INFO_AND_BUILD_TYPE}
    OUTPUT_VAR WIN32_VERSION_STRING
)

# Set Win32 icon path.
set(WIN32_ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/res/icons/game_icon.ico")

configure_file("res/win32/res.rc.template" "${CMAKE_BINARY_DIR}/res.rc" @ONLY)
set_source_files_properties("${CMAKE_BINARY_DIR}/res.rc" PROPERTIES
    OBJECT_DEPENDS "${WIN32_ICON_PATH}")
add_executable(LibertyRecomp ${LIBERTY_RECOMP_CXX_SOURCES} "${CMAKE_BINARY_DIR}/res.rc")

# Subsistema mÃƒÂ­nimo Windows 8.1 (6.03). Sin consola en Release.
target_link_options(LibertyRecomp PRIVATE
    "$<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS,6.03>"
    "$<$<CONFIG:Release>:/ENTRY:mainCRTStartup>"
    "$<$<NOT:$<CONFIG:Release>>:/SUBSYSTEM:CONSOLE,6.03>"
)

# Ã¢â€â‚¬Ã¢â€â‚¬ LibrerÃƒÂ­as header-only / fuente locales (sin vcpkg) Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬
# Se tomaron de LIBERTY_RECOMP_THIRDPARTY_ROOT; cada ruta se puede cambiar con
# -DLIBERTY_<X>_INCLUDE_DIR=...
function(liberty_add_header_only TARGET_NAME INCLUDE_DIR PROBE_HEADER)
    if (NOT EXISTS "${INCLUDE_DIR}/${PROBE_HEADER}")
        message(FATAL_ERROR
            "No se encontrÃƒÂ³ ${PROBE_HEADER} en '${INCLUDE_DIR}'.\n"
            "Indica la carpeta correcta con -D${TARGET_NAME}_DIR=<ruta> .")
    endif()
    add_library(${TARGET_NAME} INTERFACE)
    target_include_directories(${TARGET_NAME} INTERFACE "${INCLUDE_DIR}")
    if (ARGN)
        target_compile_definitions(${TARGET_NAME} INTERFACE ${ARGN})
    endif()
endfunction()

set(liberty_fmt_DIR    "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/fmt/include"            CACHE PATH "fmt (header-only)")
set(liberty_toml_DIR   "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/tomlplusplus/include"   CACHE PATH "toml++ (header-only)")
set(liberty_xxhash_DIR "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/xxHash"                 CACHE PATH "xxHash (XXH_INLINE_ALL)")
set(liberty_zstd_DIR   "${LIBERTY_RECOMP_THIRDPARTY_ROOT}/zstd"                   CACHE PATH "zstd (fuentes, se compila local)")

liberty_add_header_only(liberty_fmt    "${liberty_fmt_DIR}"    "fmt/core.h"        FMT_HEADER_ONLY)
liberty_add_header_only(liberty_toml   "${liberty_toml_DIR}"   "toml++/toml.hpp")
liberty_add_header_only(liberty_xxhash "${liberty_xxhash_DIR}" "xxhash.h"          XXH_INLINE_ALL)

# zstd no es header-only: se compila desde fuentes como biblioteca estÃƒÂ¡tica local.
if (TARGET libzstd_static)
    set(LIBERTY_ZSTD_TARGET libzstd_static)
else()
    if (NOT EXISTS "${liberty_zstd_DIR}/lib/zstd.h")
        message(FATAL_ERROR
            "No se encontrÃƒÂ³ zstd.h en '${liberty_zstd_DIR}/lib'. "
            "Usa -Dliberty_zstd_DIR=<carpeta raÃƒÂ­z de zstd>.")
    endif()
    file(GLOB LIBERTY_ZSTD_SOURCES
        "${liberty_zstd_DIR}/lib/common/*.c"
        "${liberty_zstd_DIR}/lib/compress/*.c"
        "${liberty_zstd_DIR}/lib/decompress/*.c")
    add_library(liberty_zstd STATIC ${LIBERTY_ZSTD_SOURCES})
    target_include_directories(liberty_zstd PUBLIC "${liberty_zstd_DIR}/lib")
    target_compile_definitions(liberty_zstd PRIVATE ZSTD_DISABLE_ASM=1 ZSTD_MULTITHREAD=0)
    set(LIBERTY_ZSTD_TARGET liberty_zstd)
endif()

# Cabeceras de xbox.h (stdafx.h lo incluye). Solo include, no se enlaza nada.
set(LIBERTY_XBOX_HEADERS_DIR "${LIBERTY_RECOMP_TOOLS_ROOT}/XenonRecomp/XenonUtils" CACHE PATH
    "Carpeta que contiene xbox.h")
if (EXISTS "${LIBERTY_XBOX_HEADERS_DIR}/xbox.h")
    target_include_directories(LibertyRecomp PRIVATE "${LIBERTY_XBOX_HEADERS_DIR}")
else()
    message(WARNING "xbox.h no encontrado en '${LIBERTY_XBOX_HEADERS_DIR}'; define LIBERTY_XBOX_HEADERS_DIR.")
endif()

# Ã¢â€â‚¬Ã¢â€â‚¬ LibrerÃƒÂ­as nativas del Windows 8.1 SDK + LibertyRecompLib Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬
target_link_libraries(LibertyRecomp PRIVATE
    d3d11
    dxgi
    d3dcompiler
    xinput
    xaudio2
    winmm
    user32
    gdi32
 ws2_32
    shell32
    ole32
    LibertyRecompLib
    liberty_fmt
    liberty_toml
    liberty_xxhash
    ${LIBERTY_ZSTD_TARGET}
)

# graine SDK runtime libraries (solo si el target existe en el ÃƒÂ¡rbol)
if(USE_REXGLUE_RUNTIME)
    target_compile_definitions(LibertyRecomp PRIVATE REX_USE_FULL_SDK)
    # Suppress rexkernels Vd*/Xam* PPC_HOOKs - Liberty owns those directly
    target_compile_definitions(LibertyRecomp PRIVATE LIBERTY_RECOMP_OVERRIDES)
    foreach(_rex_target rex::core rex::system rex::kernel rex::audio)
        if (TARGET ${_rex_target})
            target_link_libraries(LibertyRecomp PRIVATE ${_rex_target})
        endif()
    endforeach()
endif()

target_include_directories(LibertyRecomp PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../LibertyRecompLib"
    ${CMAKE_CURRENT_SOURCE_DIR}
    "${CMAKE_CURRENT_SOURCE_DIR}/api"
    "${CMAKE_CURRENT_SOURCE_DIR}/gpu/plume"   # plume_render_interface.h
    ${LIBERTY_RECOMP_THIRDPARTY_INCLUDES}
    "${CMAKE_CURRENT_SOURCE_DIR}/../glue/rexglue-sdk-main/thirdparty/cli11/include"
)

target_precompile_headers(LibertyRecomp PUBLIC ${LIBERTY_RECOMP_PRECOMPILED_HEADERS})

# =============================================================================
# Shaders: fxc.exe -> D3D11 Feature Level 9_x (bytecode DXBC embebido en .h)
# =============================================================================
find_program(LIBERTY_FXC_EXECUTABLE fxc
    HINTS
        "$ENV{WindowsSdkDir}/bin/x86"
        "$ENV{ProgramFiles\(x86\)}/Windows Kits/8.1/bin/x86"
        "C:/Program Files (x86)/Windows Kits/8.1/bin/x86"
)
if (LIBERTY_FXC_EXECUTABLE)
    message(STATUS "fxc: ${LIBERTY_FXC_EXECUTABLE} (nivel ${LIBERTY_RECOMP_D3D11_FEATURE_LEVEL})")
else()
    message(STATUS "fxc.exe no encontrado: se usarÃƒÂ¡n los .dxbc.h ya generados, si existen.")
endif()

function(compile_shader FILE_PATH PROFILE_PREFIX)
    set(HLSL_FILE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/gpu/shader/hlsl/${FILE_PATH}.hlsl)
    cmake_path(GET HLSL_FILE_PATH STEM HLSL_NAME)
    set(DXBC_HEADER ${HLSL_FILE_PATH}.dxbc.h)
    set(SHADER_PROFILE ${PROFILE_PREFIX}_4_0_level_${LIBERTY_RECOMP_D3D11_FEATURE_LEVEL})

    if (LIBERTY_FXC_EXECUTABLE)
        add_custom_command(
            OUTPUT ${DXBC_HEADER}
            COMMAND ${LIBERTY_FXC_EXECUTABLE} /nologo /T ${SHADER_PROFILE} /E shaderMain /O3
                    /D LIBERTY_RECOMP /Fh ${DXBC_HEADER} /Vn g_${HLSL_NAME}_dxbc ${HLSL_FILE_PATH}
            DEPENDS ${HLSL_FILE_PATH}
            VERBATIM
        )
    elseif (NOT EXISTS "${DXBC_HEADER}")
        message(FATAL_ERROR
            "fxc.exe no encontrado y falta ${DXBC_HEADER}.\n"
            "Instala el Windows 8.1 SDK o usa -DLIBERTY_FXC_EXECUTABLE=<ruta a fxc.exe>.")
    endif()
    target_sources(LibertyRecomp PRIVATE ${DXBC_HEADER})
endfunction()

function(compile_vertex_shader FILE_PATH)
    compile_shader(${FILE_PATH} vs)
endfunction()

function(compile_pixel_shader FILE_PATH)
    compile_shader(${FILE_PATH} ps)
endfunction()

# Shaders esenciales + blur gaussiano (sin HDR, MSAA resolve, TAA, SMAA ni FSR1)
compile_vertex_shader(copy_vs)
compile_pixel_shader(copy_color_ps)
compile_pixel_shader(copy_depth_ps)
compile_vertex_shader(csd_vs)
compile_vertex_shader(csd_no_tex_vs)
compile_pixel_shader(csd_filter_ps)
compile_pixel_shader(blend_color_alpha_ps)
compile_pixel_shader(gamma_correction_ps)
compile_vertex_shader(imgui_vs)
compile_pixel_shader(imgui_ps)
compile_pixel_shader(gaussian_blur_3x3)
compile_pixel_shader(gaussian_blur_5x5)

function(generate_aggregate_header INPUT_DIRECTORY OUTPUT_FILE)
    get_filename_component(ABS_OUTPUT_FILE "${OUTPUT_FILE}" ABSOLUTE)
    file(GLOB_RECURSE HEADER_FILES "${INPUT_DIRECTORY}/*.h")
    set(HEADER_CONTENT "#pragma once\n\n")

    foreach(HEADER_FILE IN LISTS HEADER_FILES)
        get_filename_component(ABS_HEADER_FILE "${HEADER_FILE}" ABSOLUTE)
        if (ABS_HEADER_FILE STREQUAL ABS_OUTPUT_FILE)
            continue()
        endif()
        file(RELATIVE_PATH RELATIVE_HEADER_FILE "${INPUT_DIRECTORY}" "${HEADER_FILE}")
        string(APPEND HEADER_CONTENT "#include \"${RELATIVE_HEADER_FILE}\"\n")
    endforeach()

    if (EXISTS "${OUTPUT_FILE}")
        file(READ "${OUTPUT_FILE}" EXISTING_CONTENT)
        if (EXISTING_CONTENT STREQUAL HEADER_CONTENT)
            return()
        endif()
    endif()

    file(WRITE "${OUTPUT_FILE}" "${HEADER_CONTENT}")
endfunction()

generate_aggregate_header(
    "${CMAKE_CURRENT_SOURCE_DIR}/api"
    "${CMAKE_CURRENT_SOURCE_DIR}/api/Liberty.h"
)

set(RESOURCES_SOURCE_PATH "${PROJECT_SOURCE_DIR}/../LibertyRecompResources")
set(RESOURCES_OUTPUT_PATH "${PROJECT_SOURCE_DIR}/res")

## Miscellaneous ##
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/bc_diff/button_bc_diff.bin" DEST_FILE "${RESOURCES_OUTPUT_PATH}/bc_diff/button_bc_diff.bin" ARRAY_NAME "g_button_bc_diff" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/font/im_font_atlas.bin" DEST_FILE "${RESOURCES_OUTPUT_PATH}/font/im_font_atlas.bin" ARRAY_NAME "g_im_font_atlas" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/font/im_font_atlas.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/font/im_font_atlas.dds" ARRAY_NAME "g_im_font_atlas_texture" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/achievements_menu/trophy.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/achievements_menu/trophy.dds" ARRAY_NAME "g_trophy" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/button_window.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/button_window.dds" ARRAY_NAME "g_button_window" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/controller.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/controller.dds" ARRAY_NAME "g_controller" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/libertyrecomp.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/libertyrecomp.dds" ARRAY_NAME "g_libertyrecomp" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/kbm.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/kbm.dds" ARRAY_NAME "g_kbm" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/main_menu1.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/main_menu1.dds" ARRAY_NAME "g_main_menu1" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/main_menu7.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/main_menu7.dds" ARRAY_NAME "g_main_menu7" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/main_menu8.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/main_menu8.dds" ARRAY_NAME "g_main_menu8" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/main_menu9.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/main_menu9.dds" ARRAY_NAME "g_main_menu9" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/arrow.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/arrow.dds" ARRAY_NAME "g_arrow" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/window.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/window.dds" ARRAY_NAME "g_window" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/common/select_arrow.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/common/select_arrow.dds" ARRAY_NAME "g_select_arrow" COMPRESSION_TYPE "zstd")

## Installer ##
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/gta4_logo.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/gta4_logo.dds" ARRAY_NAME "g_gta4_logo" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/DLC/tlad_logo.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/DLC/tlad_logo.dds" ARRAY_NAME "g_tlad_logo" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/DLC/tbogt_logo.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/DLC/tbogt_logo.dds" ARRAY_NAME "g_tbogt_logo" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_001.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_001.dds" ARRAY_NAME "g_install_001" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_002.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_002.dds" ARRAY_NAME "g_install_002" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_003.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_003.dds" ARRAY_NAME "g_install_003" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_004.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_004.dds" ARRAY_NAME "g_install_004" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_005.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_005.dds" ARRAY_NAME "g_install_005" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_006.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_006.dds" ARRAY_NAME "g_install_006" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_007.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_007.dds" ARRAY_NAME "g_install_007" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/images/installer/install_008.dds" DEST_FILE "${RESOURCES_OUTPUT_PATH}/images/installer/install_008.dds" ARRAY_NAME "g_install_008" COMPRESSION_TYPE "zstd")

## Game Icon ##
# El icono de escritorio estÃƒÂ¡ versionado y no depende del archivo externo de
# recursos. Los .c/.h generados quedan en el ÃƒÂ¡rbol de compilaciÃƒÂ³n.
set(LIBERTY_DESKTOP_ICON_GENERATED "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${LIBERTY_DESKTOP_ICON_GENERATED}/res/icons")
BIN2C(TARGET_OBJ LibertyRecomp
    SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/res/icons/game_icon.bmp"
    DEST_FILE "${LIBERTY_DESKTOP_ICON_GENERATED}/res/icons/desktop_icon.bmp"
    ARRAY_NAME "g_desktop_app_icon")
target_include_directories(LibertyRecomp PRIVATE "${LIBERTY_DESKTOP_ICON_GENERATED}")
target_compile_definitions(LibertyRecomp PRIVATE LIBERTY_RECOMP_DESKTOP_ICON)

## Button Prompts (Controller-specific XTD files) ##
set(BUTTON_PROMPTS_SOURCE "${PROJECT_SOURCE_DIR}/../LibertyRecompLib/private/button_prompts")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/xbox360/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/xbox360.xtd" ARRAY_NAME "g_button_prompts_xbox360" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/xbox_one/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/xbox_one.xtd" ARRAY_NAME "g_button_prompts_xbox_one" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/xbox_series_x/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/xbox_series_x.xtd" ARRAY_NAME "g_button_prompts_xbox_series_x" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/ps3/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/ps3.xtd" ARRAY_NAME "g_button_prompts_ps3" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/ps4/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/ps4.xtd" ARRAY_NAME "g_button_prompts_ps4" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/ps5/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/ps5.xtd" ARRAY_NAME "g_button_prompts_ps5" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/switch/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/switch.xtd" ARRAY_NAME "g_button_prompts_switch" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/steam_controller/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/steam_controller.xtd" ARRAY_NAME "g_button_prompts_steam_controller" COMPRESSION_TYPE "zstd")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${BUTTON_PROMPTS_SOURCE}/steam_deck/buttons_360.xtd" DEST_FILE "${RESOURCES_OUTPUT_PATH}/button_prompts/steam_deck.xtd" ARRAY_NAME "g_button_prompts_steam_deck" COMPRESSION_TYPE "zstd")

## Audio ##
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/music/installer.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/music/installer.ogg" ARRAY_NAME "g_installer_music")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/sounds/window_open.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/sounds/window_open.ogg" ARRAY_NAME "g_window_open")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/sounds/window_close.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/sounds/window_close.ogg" ARRAY_NAME "g_window_close")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/sounds/cursor2.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/sounds/cursor2.ogg" ARRAY_NAME "g_cursor2")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/sounds/deside.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/sounds/deside.ogg" ARRAY_NAME "g_deside")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/sounds/move.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/sounds/move.ogg" ARRAY_NAME "g_move")
BIN2C(TARGET_OBJ LibertyRecomp SOURCE_FILE "${RESOURCES_SOURCE_PATH}/sounds/main_deside.ogg" DEST_FILE "${RESOURCES_OUTPUT_PATH}/sounds/main_deside.ogg" ARRAY_NAME "g_main_deside")

target_include_directories(LibertyRecomp PUBLIC
    "${CMAKE_SOURCE_DIR}/thirdparty/simde"
    "${CMAKE_SOURCE_DIR}/thirdparty/fmt/include"
    "${CMAKE_SOURCE_DIR}/thirdparty/spdlog/include"
    "${CMAKE_SOURCE_DIR}/thirdparty/tomlplusplus/include"
    "${CMAKE_SOURCE_DIR}/thirdparty/xxHash"
    "${CMAKE_SOURCE_DIR}/glue/rexglue-sdk-main/include"
)
target_compile_options(LibertyRecomp PRIVATE /utf-8 /EHsc /Zc:preprocessor /FI"${CMAKE_SOURCE_DIR}/LibertyRecompLib/msvc_arm32_compat.h")

target_compile_definitions(LibertyRecomp PUBLIC SIMDE_NO_ALIGN_AS=1)


target_include_directories(LibertyRecomp PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/gpu/plume"
    "${CMAKE_SOURCE_DIR}/thirdparty/zlib"
    "${CMAKE_SOURCE_DIR}/thirdparty/winrt_stubs"
    "${CMAKE_SOURCE_DIR}/glue/rexglue-sdk-main/gta4-recomp/generated"
)


# LIBERTY_ARM32_FINAL_INC
target_include_directories(LibertyRecomp PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/gpu/plume" "${CMAKE_CURRENT_SOURCE_DIR}/hid" "${CMAKE_SOURCE_DIR}/thirdparty/imgui" "${CMAKE_SOURCE_DIR}/thirdparty/imgui/backends" "${CMAKE_SOURCE_DIR}/thirdparty/zlib" "${CMAKE_SOURCE_DIR}/thirdparty/winrt_stubs" "${CMAKE_SOURCE_DIR}/glue/rexglue-sdk-main/gta4-recomp/generated")




# LIBERTY_PLUME_INC_OK
target_include_directories(LibertyRecomp PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/gpu/plume" "${CMAKE_CURRENT_SOURCE_DIR}/hid" "${CMAKE_SOURCE_DIR}/thirdparty/imgui" "${CMAKE_SOURCE_DIR}/thirdparty/imgui/backends" "${CMAKE_SOURCE_DIR}/thirdparty/zlib" "${CMAKE_SOURCE_DIR}/thirdparty/winrt_stubs" "${CMAKE_SOURCE_DIR}/glue/rexglue-sdk-main/gta4-recomp/generated")

 (https://github.com)
# [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
