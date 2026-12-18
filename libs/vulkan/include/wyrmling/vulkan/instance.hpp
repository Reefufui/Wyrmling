#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <span>

namespace wyrmling {

struct InstanceCreateInfo {
  bool enable_validation;
  const char *application_name;
  std::span<const char *const> required_extensions;
  std::uint32_t application_version;
};

struct InstanceResources {
  vk::raii::Context context;
  vk::raii::Instance instance;
  vk::raii::DebugUtilsMessengerEXT debug_messenger;
};

[[nodiscard]] InstanceResources
create_instance(const InstanceCreateInfo &instance_create_info);

} // namespace wyrmling
