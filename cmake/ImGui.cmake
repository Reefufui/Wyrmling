set(imgui_dir "${PROJECT_SOURCE_DIR}/external/imgui")
if(NOT EXISTS "${imgui_dir}/imgui.cpp")
    message(FATAL_ERROR "Missing external/imgui. Run git submodule update --init --recursive.")
endif()

add_library(imgui STATIC
    "${imgui_dir}/imgui.cpp"
    "${imgui_dir}/imgui_demo.cpp"
    "${imgui_dir}/imgui_draw.cpp"
    "${imgui_dir}/imgui_tables.cpp"
    "${imgui_dir}/imgui_widgets.cpp"
    "${imgui_dir}/backends/imgui_impl_glfw.cpp"
    "${imgui_dir}/backends/imgui_impl_vulkan.cpp"
)
add_library(ImGui::ImGui ALIAS imgui)

target_include_directories(imgui SYSTEM PUBLIC
    "${imgui_dir}"
    "${imgui_dir}/backends"
)
target_compile_features(imgui PRIVATE cxx_std_17)
target_compile_definitions(imgui PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(imgui PUBLIC Vulkan::Vulkan PRIVATE glfw)
