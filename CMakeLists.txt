cmake_minimum_required(VERSION 3.24)
project(PixelsFromScratch CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Debug by default: NDebug statys undifinded so the validation layer are on
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# load the external
add_subdirectory(external/SDL3)
add_subdirectory(external/glm)

# Dear ImGui core + SDL3 platform backend, without a renderer backend: the framework brings its own Metal 4 renderer
# (common/src/imgui_impl_metal4.cpp), because the upstream Metal backend only speaks the Metal 3 encoder API.
add_library(imgui_core STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_demo.cpp
    external/imgui/backends/imgui_impl_sdl3.cpp)
target_include_directories(imgui_core PUBLIC external/imgui external/imgui/backends)
target_link_libraries(imgui_core PUBLIC SDL3::SDL3)

# project options
option(BUILD_RASTERIZATION "Build the Rasterization project" ON)

if(BUILD_RASTERIZATION)
    add_subdirectory(Rasterization)
endif()
