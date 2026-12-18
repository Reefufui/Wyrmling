#include "wyrmling/vulkan/device.hpp"

#include <spdlog/spdlog.h>
#include <vulkan/vulkan_raii.hpp>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <optional>
#include <ranges>
#include <span>
#include <stdexcept>

namespace wyrmling {

namespace {

[[nodiscard]] bool
supports_required_extensions(const vk::raii::PhysicalDevice &physical_device,
                             std::span<const char *const> required_extensions) {

  if (required_extensions.empty()) {
    return true;
  }

  const auto available_extensions =
      physical_device.enumerateDeviceExtensionProperties();

  return std::ranges::all_of(required_extensions, [&](const char *required) {
    return std::ranges::any_of(
        available_extensions, [&](const auto &available) {
          return std::strcmp(available.extensionName.data(), required) == 0;
        });
  });
}

[[nodiscard]] std::optional<PhysicalDeviceSelection>
evaluate_physical_device(const vk::raii::PhysicalDevice &physical_device,
                         std::span<const char *const> required_extensions,
                         vk::SurfaceKHR surface) {
  if (physical_device.getProperties().apiVersion < vk::ApiVersion13) {
    return std::nullopt;
  }

  if (!supports_required_extensions(physical_device, required_extensions)) {
    return std::nullopt;
  }

  std::optional<std::uint32_t> graphics_index;
  std::optional<std::uint32_t> presentation_index;

  const auto families = physical_device.getQueueFamilyProperties();

  for (const auto &[index, family] : std::views::enumerate(families)) {
    const auto i = static_cast<std::uint32_t>(index);

    const bool supports_graphics =
        static_cast<bool>(family.queueFlags & vk::QueueFlagBits::eGraphics);

    const bool supports_presentation =
        surface && physical_device.getSurfaceSupportKHR(i, surface);

    if (supports_graphics && supports_presentation) {
      graphics_index = i;
      presentation_index = i;
      break;
    }

    if (supports_graphics && !graphics_index) {
      graphics_index = i;
    }

    if (supports_presentation && !presentation_index) {
      presentation_index = i;
    }

    // Offscreen rendering only requires graphics.
    if (!surface && graphics_index) {
      break;
    }
  }

  if (!graphics_index || (surface && !presentation_index)) {
    return std::nullopt;
  }

  return PhysicalDeviceSelection{
      .physical_device = physical_device,
      .graphics_queue_family_index = *graphics_index,
      .presentation_queue_family_index = presentation_index,
  };
}

} // namespace

PhysicalDeviceSelection
pick_physical_device(const vk::raii::Instance &instance,
                     const std::span<const char *const> required_extensions,
                     vk::SurfaceKHR surface) {
  for (const auto &device : instance.enumeratePhysicalDevices()) {
    if (auto selection =
            evaluate_physical_device(device, required_extensions, surface)) {
      const auto properties = device.getProperties();

      spdlog::info("Selected GPU: {}", properties.deviceName.data());
      const auto version = properties.apiVersion;

      spdlog::info("Device Vulkan API: {}.{}.{}", VK_API_VERSION_MAJOR(version),
                   VK_API_VERSION_MINOR(version),
                   VK_API_VERSION_PATCH(version));

      spdlog::debug("Graphics queue family: {}",
                    selection->graphics_queue_family_index);

      if (const auto index = selection->presentation_queue_family_index) {
        spdlog::debug("Presentation queue family: {}", *index);
      }

      return *selection;
    }
  }

  throw std::runtime_error("No suitable physical device found.");
}

} // namespace wyrmling
