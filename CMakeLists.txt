cmake_minimum_required(VERSION 3.25)
project(Wyrmling LANGUAGES CXX)

option(WYRMLING_BUILD_VIEWER "Build the interactive GLFW viewer" ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

find_package(Vulkan 1.3 REQUIRED)
include(cmake/LiteMath.cmake)
include(cmake/Spdlog.cmake)
add_subdirectory(libs/vulkan)

if(WYRMLING_BUILD_VIEWER)
    add_subdirectory(apps/viewer)
endif()
