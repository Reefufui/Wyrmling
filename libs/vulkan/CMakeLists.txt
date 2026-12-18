add_library(wyrmling_vulkan STATIC
    src/instance.cpp
    src/device.cpp
)

add_library(wyrmling::vulkan ALIAS wyrmling_vulkan)

target_compile_features(wyrmling_vulkan PUBLIC cxx_std_23)

target_compile_definitions(wyrmling_vulkan PUBLIC
    VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
)

target_include_directories(wyrmling_vulkan PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(wyrmling_vulkan
    PUBLIC
        Vulkan::Vulkan
    PRIVATE
        spdlog::spdlog
)

