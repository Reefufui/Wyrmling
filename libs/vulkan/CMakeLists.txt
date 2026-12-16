# TODO: switch to STATIC, list sources explicitly and change INTERFACE to PUBLIC
add_library(wyrmling_vulkan INTERFACE)
add_library(wyrmling::vulkan ALIAS wyrmling_vulkan)

target_compile_features(wyrmling_vulkan INTERFACE cxx_std_23)
target_include_directories(wyrmling_vulkan INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(wyrmling_vulkan INTERFACE Vulkan::Vulkan)
