cmake_minimum_required(VERSION 3.24)
set(MERCENARIES_PS5_SYSROOT "$ENV{MERCENARIES_PS5_SYSROOT}" CACHE PATH "User-supplied PS5 target sysroot")
project(mercenaries_ps5 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_C_COMPILER_TARGET STREQUAL "x86_64-sie-ps5")
    message(FATAL_ERROR "Use cmake/ps5.cmake: targets must contain PS5 objects")
endif()

get_filename_component(MERCENARIES_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
set(MERCENARIES_PORT "${MERCENARIES_ROOT}/ports/mercenaries")
set(MERCENARIES_PS5_DEV_CATALOG_DIR "${MERCENARIES_ROOT}/build/ps5/dev-catalog" CACHE PATH "Pre-generated developer catalog includes")
if(NOT EXISTS "${MERCENARIES_PS5_DEV_CATALOG_DIR}/dev_vehicle_catalog.inc" OR
   NOT EXISTS "${MERCENARIES_PS5_DEV_CATALOG_DIR}/dev_troop_catalog.inc")
    include("${MERCENARIES_PORT}/scripts/Dev-Vehicle-Catalog.cmake")
endif()
set(MERCENARIES_BUILD_GEN "${CMAKE_CURRENT_BINARY_DIR}/merc-generated")
file(MAKE_DIRECTORY "${MERCENARIES_BUILD_GEN}")
set(MOD_GAMEPLAY_FILE "${MERCENARIES_PORT}/src/mod_gameplay.lua")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${MOD_GAMEPLAY_FILE}")
file(READ "${MOD_GAMEPLAY_FILE}" MOD_GAMEPLAY_SOURCE)
string(REPLACE "\\" "\\\\" MOD_GAMEPLAY_SOURCE "${MOD_GAMEPLAY_SOURCE}")
string(REPLACE "\"" "\\\"" MOD_GAMEPLAY_SOURCE "${MOD_GAMEPLAY_SOURCE}")
string(REPLACE "\r" "" MOD_GAMEPLAY_SOURCE "${MOD_GAMEPLAY_SOURCE}")
string(REPLACE "\n" "\\n\"\n\"" MOD_GAMEPLAY_SOURCE "${MOD_GAMEPLAY_SOURCE}")
configure_file("${MERCENARIES_PORT}/src/mod_gameplay_script.h.in" "${MERCENARIES_BUILD_GEN}/mod_gameplay_script.h" @ONLY)
set(WMD_FIX_FILE "${MERCENARIES_PORT}/src/wmd_inspectors.lua")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${WMD_FIX_FILE}")
file(READ "${WMD_FIX_FILE}" WMD_FIX_SOURCE)
string(REPLACE "\\" "\\\\" WMD_FIX_SOURCE "${WMD_FIX_SOURCE}")
string(REPLACE "\"" "\\\"" WMD_FIX_SOURCE "${WMD_FIX_SOURCE}")
string(REPLACE "\r" "" WMD_FIX_SOURCE "${WMD_FIX_SOURCE}")
string(REPLACE "\n" "\\n\"\n\"" WMD_FIX_SOURCE "${WMD_FIX_SOURCE}")
set(WMD_FIX_SOURCE "\"${WMD_FIX_SOURCE}\"")
configure_file("${MERCENARIES_PORT}/src/wmd_inspectors_script.h.in" "${MERCENARIES_BUILD_GEN}/wmd_inspectors_script.h" @ONLY)
set(RT "${MERCENARIES_ROOT}/src")
set(MERCENARIES_PS5_DEPS_ROOT "${MERCENARIES_ROOT}/build/deps" CACHE PATH "Pinned PS5 build dependencies")
set(MERCENARIES_SDL_SOURCE "${MERCENARIES_PS5_DEPS_ROOT}/sdl3" CACHE PATH "Patched SDL3 source")
set(MERCENARIES_SDL_BUILD "${MERCENARIES_ROOT}/build/ps5/sdl3" CACHE PATH "PS5 SDL3 build")
set(MERCENARIES_NATIVE_SHADERS "${MERCENARIES_ROOT}/build/ps5/native-shaders" CACHE PATH "DXC host shaders")
set(MERCENARIES_PS5_TITLE_ID "PPSA99024" CACHE STRING "Mercenaries PS5 title ID")
if(NOT MERCENARIES_PS5_TITLE_ID MATCHES "^PPSA[0-9][0-9][0-9][0-9][0-9]$")
    message(FATAL_ERROR "MERCENARIES_PS5_TITLE_ID must be PPSA and five digits")
endif()

file(GLOB_RECURSE merc_gen CONFIGURE_DEPENDS
    "${MERCENARIES_PORT}/src/recomp/gen/*.c")
if(NOT merc_gen)
    message(FATAL_ERROR "No Mercenaries lift found; generate src/recomp/gen from the verified retail XBE")
endif()

set(runtime_sources
    kernel/kernel_path.c kernel/kernel_pool.c kernel/kernel_rtl.c
    kernel/kernel_memory.c kernel/kernel_file.c kernel/kernel_thread.c
    kernel/kernel_sync.c kernel/kernel_hal.c kernel/kernel_xbox.c
    kernel/kernel_ob.c kernel/kernel_io.c kernel/kernel_crypto.c
    kernel/kernel_thunks.c kernel/kernel_bridge.c
    audio/dsound_device.c
    apu/apu_core.c apu/apu_vp.c apu/apu_dsp.c apu/apu_mmio_hook.c
)
list(TRANSFORM runtime_sources PREPEND "${RT}/")

add_library(merc_runtime STATIC ${runtime_sources})
add_library(merc_host STATIC
    src/runtime_compat_ps5.c src/graphics_ps5.c
    src/input_ps5.c src/pad_map.c src/audio_ps5.c src/mmio_ps5.c
    src/memory_ps5.c src/font_ps5.c src/video_ps5.c src/buttons_ps5.c
    src/sha256.c src/host_files.c src/profile_ini.c src/preview_log_ps5.c
    src/nv2a_ps5_compat.c src/merc_optional_ps5.c)
add_library(merc_game STATIC
    "${MERCENARIES_PORT}/src/recomp_manual.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/src/dev_missions.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/src/recomp_prompts.c"
    "${MERCENARIES_PORT}/src/mod_compatibility.c"
    "${MERCENARIES_PORT}/src/mod_gameplay.c"
    "${MERCENARIES_PORT}/src/mod_extensions.c"
    "${MERCENARIES_PORT}/src/recomp_world_properties.c"
    "${MERCENARIES_PORT}/src/shop_config.c"
    "${MERCENARIES_PORT}/src/audio_bank_fixes.c"
    "${MERCENARIES_PORT}/src/ps2_upgrades.c"
    "${MERCENARIES_PORT}/src/recomp_options.c"
    "${MERCENARIES_PORT}/src/recomp_original_bugs.c"
    "${MERCENARIES_PORT}/src/boids.c"
    "${MERCENARIES_PORT}/src/mission_script_fixes.c"
    "${MERCENARIES_PORT}/src/recomp_ui.c"
    "${MERCENARIES_PORT}/src/recomp_controls.c"
    "${MERCENARIES_PORT}/src/chapter_return.c"
    "${MERCENARIES_PORT}/src/recomp_options_menu.c"
    "${MERCENARIES_PORT}/src/free_cam.c"
    ${merc_gen})

foreach(target merc_runtime merc_host merc_game)
    target_compile_definitions(${target} PRIVATE MERCENARIES_PS5=1 RESOT_PS5=1 RESOT_RUNTIME_RETAIL=1)
    target_include_directories(${target} PRIVATE
        "${CMAKE_CURRENT_LIST_DIR}/compat"
        "${CMAKE_CURRENT_BINARY_DIR}"
        "${MERCENARIES_PS5_DEV_CATALOG_DIR}"
        "${MERCENARIES_PORT}/src" "${MERCENARIES_PORT}/src/recomp"
        "${MERCENARIES_PORT}/src/recomp/gen"
        "${MERCENARIES_ROOT}/src/kernel" "${MERCENARIES_BUILD_GEN}"
        "${MERCENARIES_ROOT}/src/apu" "${MERCENARIES_ROOT}/src/nv2a" "${MERCENARIES_ROOT}/src/d3d"
        "${RT}" "${RT}/kernel" "${RT}/platform" "${RT}/apu"
        "${RT}/nv2a" "${RT}/usb" "${RT}/input" "${RT}/audio" "${RT}/video" "${RT}/d3d"
        "${CMAKE_CURRENT_LIST_DIR}/vendor/xboxrecomp/include")
    target_compile_options(${target} PRIVATE -fwrapv -fsigned-char -ffp-contract=off
        -fno-strict-aliasing -ffunction-sections -fdata-sections -Wno-format
        -Wno-unused-value -Wno-parentheses-equality -Wno-pointer-sign
        -Wno-unreachable-code-generic-assoc)
endforeach()

target_compile_definitions(merc_host PRIVATE RESOT_PS5_DIRECT_MEMORY=1)

option(MERCENARIES_PS5_GPU "Compile the native SDL3/Vulkan renderer" OFF)
if(MERCENARIES_PS5_GPU)
    foreach(required "${MERCENARIES_SDL_BUILD}/libSDL3.a" "${MERCENARIES_NATIVE_SHADERS}/nv2a_native_shaders.h")
        if(NOT EXISTS "${required}")
            message(FATAL_ERROR "Missing renderer dependency: ${required}")
        endif()
    endforeach()
    add_library(SDL3::SDL3-static STATIC IMPORTED GLOBAL)
    set_target_properties(SDL3::SDL3-static PROPERTIES IMPORTED_LOCATION "${MERCENARIES_SDL_BUILD}/libSDL3.a"
        INTERFACE_INCLUDE_DIRECTORIES "${MERCENARIES_SDL_SOURCE}/include")
    add_subdirectory(render shader-compiler)
    target_compile_definitions(merc_runtime PRIVATE RESOT_PS5_GPU=1 RESOT_PS5_DIRECT_MEMORY=1)
    target_sources(merc_runtime PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src/ps5_vulkan_compat.c")
    target_include_directories(merc_runtime PRIVATE "${MERCENARIES_NATIVE_SHADERS}" "${CMAKE_CURRENT_LIST_DIR}/render")
    target_link_libraries(merc_runtime PUBLIC SDL3::SDL3-static merc_shader_compiler)
    target_link_libraries(merc_runtime PUBLIC "${MERCENARIES_PS5_SYSROOT}/lib/libvulkan_radeon.ps5.a")
    target_compile_definitions(merc_host PRIVATE RESOT_PS5_DIRECT_MEMORY=1)
    target_include_directories(merc_runtime PRIVATE "${PS5_PAYLOAD_SDK}/target/include")
endif()

add_library(merc_start OBJECT src/main_ps5.c)
target_compile_definitions(merc_start PRIVATE MERCENARIES_PS5=1 RESOT_PS5=1 RESOT_RUNTIME_RETAIL=1
    RESOT_PS5_TITLE_ID="${MERCENARIES_PS5_TITLE_ID}"
    RESOT_TARGET_ID="mercenaries" RESOT_TARGET_NAME="Mercenaries"
    RESOT_XBE_SHA256="AA08EA21D952AC35F49C02C7E2ED08AA25AD7535FBBBCCC95636775F37BE99D7"
    RESOT_UPSTREAM_RELEASE="Mercenaries-Recompiled" RESOT_UPSTREAM_COMMIT="local-static-lift")
target_include_directories(merc_start PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/compat" "${CMAKE_CURRENT_LIST_DIR}/src" "${MERCENARIES_PORT}/src"
    "${MERCENARIES_PORT}/src/recomp" "${RT}" "${RT}/kernel"
    "${RT}/platform" "${RT}/apu" "${MERCENARIES_SDL_SOURCE}/include")


# Link the complete native PS5 application.
add_executable(mercenaries_ps5 $<TARGET_OBJECTS:merc_start>)
if(MERCENARIES_PS5_GPU)
    target_link_options(mercenaries_ps5 PRIVATE --undefined=annotate_CmdBindPipeline --undefined=annotate_CmdBindPipelineShaderGroupNV)
endif()
target_link_libraries(mercenaries_ps5 PRIVATE merc_game merc_host merc_runtime "${PS5_PAYLOAD_SDK}/target/lib/libps5platform.a")
if(MERCENARIES_PS5_GPU)
    target_link_libraries(mercenaries_ps5 PRIVATE "${MERCENARIES_PS5_SYSROOT}/lib/libz.a" -lSceAgc -lSceAgcDriver)
endif()
set_target_properties(mercenaries_ps5 PROPERTIES
    OUTPUT_NAME "MercenariesRecompiled"
    SUFFIX ".elf"
    LINKER_LANGUAGE CXX)

target_sources(merc_runtime PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/src/memory_layout_ps5.c"
    "${CMAKE_CURRENT_LIST_DIR}/src/guest_event_ps5.c"
    "${CMAKE_CURRENT_LIST_DIR}/vendor/xboxrecomp/src/platform/win32_compat.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/audio/wma_decoder.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/kernel/icall_feedback.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/kernel/recomp_trace.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/kernel/nv2a_pb_scan.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/kernel/nv2a_pb_exec.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/kernel/nv2a_vsh_interp.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/kernel/nv2a_combiner.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/usb/ohci.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/usb/usb_gamepad.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/video/video_player.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/video/video_pump.c"
    "${MERCENARIES_ROOT}/ports/mercenaries/ps5/vendor/xboxrecomp/src/video/fb_present.c"
)

# Report every missing native interface in one linker pass.
target_link_libraries(mercenaries_ps5 PRIVATE --error-limit=0)