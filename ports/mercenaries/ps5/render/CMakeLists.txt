set(MERCENARIES_PS5_DEPS_ROOT "$ENV{MERCENARIES_PS5_DEPS_ROOT}" CACHE PATH "User-supplied PS5 build dependencies")
# Native shader translation uses the PS5-built static glslang and SPIRV-Tools archives.
# The console's bundled CMake bootstrap cannot configure dependency projects that call export().
cmake_minimum_required(VERSION 3.22)
enable_language(CXX)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(MERCENARIES_PS5_GLSLANG_ARCHIVE
    "${MERCENARIES_ROOT}/build/ps5/glslang/libglslang-combined.a"
    CACHE FILEPATH "PS5-built glslang/SPIR-V archive")
set(MERCENARIES_PS5_SPIRV_TOOLS_ROOT
    "${MERCENARIES_PS5_DEPS_ROOT}/spirv-tools-install"
    CACHE PATH "PS5-built SPIRV-Tools installation")
foreach(required
        "${MERCENARIES_PS5_GLSLANG_ARCHIVE}"
        "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/lib/libSPIRV-Tools-opt.a"
        "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/lib/libSPIRV-Tools.a"
        "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/lib/libSPIRV-Tools-link.a")
    if(NOT EXISTS "${required}")
        message(FATAL_ERROR "Missing PS5 shader dependency: ${required}")
    endif()
endforeach()
add_library(merc_shader_compiler STATIC shader_compiler.cpp)
target_compile_features(merc_shader_compiler PRIVATE cxx_std_17)
target_include_directories(merc_shader_compiler PUBLIC "${CMAKE_CURRENT_LIST_DIR}")
target_include_directories(merc_shader_compiler PRIVATE
    "${MERCENARIES_PS5_DEPS_ROOT}/glslang"
    "${MERCENARIES_PS5_DEPS_ROOT}/spirv-tools/include"
    "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/include")
target_link_libraries(merc_shader_compiler PRIVATE
    "${MERCENARIES_PS5_GLSLANG_ARCHIVE}"
    "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/lib/libSPIRV-Tools-opt.a"
    "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/lib/libSPIRV-Tools-link.a"
    "${MERCENARIES_PS5_SPIRV_TOOLS_ROOT}/lib/libSPIRV-Tools.a")
