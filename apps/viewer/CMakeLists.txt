find_package(glfw3 3.3.6 CONFIG REQUIRED)
include("${PROJECT_SOURCE_DIR}/cmake/ImGui.cmake")

add_executable(wyrmling-viewer
    src/main.cpp
    src/window.cpp
)
target_compile_features(wyrmling-viewer PRIVATE cxx_std_23)
target_compile_definitions(wyrmling-viewer PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(wyrmling-viewer PRIVATE
    glfw
    ImGui::ImGui
    spdlog::spdlog
    wyrmling::vulkan
)
