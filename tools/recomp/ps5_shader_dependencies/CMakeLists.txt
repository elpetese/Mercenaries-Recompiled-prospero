cmake_minimum_required(VERSION 3.22)
project(merc_shader_dependency_validation LANGUAGES C CXX)

set(MERC_SHADER_DEPS "" CACHE PATH "Directory containing the pinned open-source checkouts")
if(NOT IS_DIRECTORY "${MERC_SHADER_DEPS}/spirv-headers/include")
  message(FATAL_ERROR "Supply the pinned SPIRV-Headers source tree")
endif()
foreach(dep IN ITEMS spirv-tools glslang)
  if(NOT EXISTS "${MERC_SHADER_DEPS}/${dep}/CMakeLists.txt")
    message(FATAL_ERROR "Missing source checkout: ${dep}")
  endif()
endforeach()
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SPIRV-Headers_SOURCE_DIR "${MERC_SHADER_DEPS}/spirv-headers" CACHE PATH "" FORCE)
set(SPIRV_TOOLS_BUILD_STATIC ON CACHE BOOL "" FORCE)
set(SPIRV_SKIP_EXECUTABLES ON CACHE BOOL "" FORCE)
set(SPIRV_SKIP_TESTS ON CACHE BOOL "" FORCE)
set(SPIRV_WERROR OFF CACHE BOOL "" FORCE)
set(SKIP_SPIRV_TOOLS_INSTALL ON CACHE BOOL "" FORCE)
set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
set(GLSLANG_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(ENABLE_HLSL OFF CACHE BOOL "" FORCE)
# The application calls the separately built SPIRV-Tools optimizer itself.
set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
add_subdirectory("${MERC_SHADER_DEPS}/spirv-tools" "${CMAKE_BINARY_DIR}/spirv-tools" EXCLUDE_FROM_ALL)
add_subdirectory("${MERC_SHADER_DEPS}/glslang" "${CMAKE_BINARY_DIR}/glslang" EXCLUDE_FROM_ALL)

# The shader translator is also compiled as a library; no target application
# is linked or executed in cross builds.
get_filename_component(port "${CMAKE_CURRENT_LIST_DIR}/../../../ports/mercenaries/ps5/render" ABSOLUTE)
add_library(merc_shader_translation STATIC "${port}/shader_compiler.cpp")
target_compile_features(merc_shader_translation PRIVATE cxx_std_17)
target_include_directories(merc_shader_translation PUBLIC "${port}" PRIVATE
  "${MERC_SHADER_DEPS}/glslang"
  "${MERC_SHADER_DEPS}/spirv-tools/include"
  "${MERC_SHADER_DEPS}/spirv-headers/include")
target_link_libraries(merc_shader_translation PRIVATE glslang::glslang
  glslang::SPIRV glslang::glslang-default-resource-limits
  SPIRV-Tools-opt SPIRV-Tools-link SPIRV-Tools-static)

add_custom_target(merc_shader_archives)
add_dependencies(merc_shader_archives
  SPIRV-Tools-static SPIRV-Tools-opt SPIRV-Tools-link
  glslang SPIRV glslang-default-resource-limits merc_shader_translation)

# Do not create or run a target application when cross-compiling.
if(NOT CMAKE_CROSSCOMPILING)
  find_package(Threads REQUIRED)
  add_executable(merc_shader_smoke smoke.cpp)
  target_compile_features(merc_shader_smoke PRIVATE cxx_std_17)
  target_include_directories(merc_shader_smoke PRIVATE
    "${MERC_SHADER_DEPS}/glslang"
    "${MERC_SHADER_DEPS}/spirv-tools/include"
    "${MERC_SHADER_DEPS}/spirv-headers/include")
  target_link_libraries(merc_shader_smoke PRIVATE merc_shader_translation
    glslang::glslang glslang::SPIRV glslang::glslang-default-resource-limits
    SPIRV-Tools-opt SPIRV-Tools-link SPIRV-Tools-static Threads::Threads)
  enable_testing()
  add_test(NAME synthetic_shader_translation COMMAND merc_shader_smoke)
endif()
