#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <span>

namespace wyrmling {

struct PhysicalDeviceSelection {
  vk::raii::PhysicalDevice physical_device;
  std::uint32_t graphics_queue_family_index;
  std::optional<std::uint32_t> presentation_queue_family_index;
};

[[nodiscard]] PhysicalDeviceSelection
pick_physical_device(const vk::raii::Instance &instance,
                     const std::span<const char *const> required_extensions,
                     vk::SurfaceKHR surface = nullptr);

} // namespace wyrmling
