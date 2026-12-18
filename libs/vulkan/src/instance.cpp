#include "wyrmling/vulkan/instance.hpp"

#include <spdlog/spdlog.h>

#include <algorithm>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace wyrmling {
namespace {

using Severity = vk::DebugUtilsMessageSeverityFlagBitsEXT;
using MessageType = vk::DebugUtilsMessageTypeFlagBitsEXT;

VKAPI_ATTR vk::Bool32 VKAPI_CALL debug_callback(
    Severity severity, vk::DebugUtilsMessageTypeFlagsEXT,
    const vk::DebugUtilsMessengerCallbackDataEXT *data, void *) noexcept {
  try {
    const char *message = data->pMessage ? data->pMessage : "(no message)";
    if (severity == Severity::eError)
      spdlog::error("[Vulkan] {}", message);
    else
      spdlog::warn("[Vulkan] {}", message);
  } catch (...) {
  }
  return VK_FALSE;
}

} // namespace

InstanceResources create_instance(const InstanceCreateInfo &info) {
  vk::raii::Context context;

  const vk::ApplicationInfo app_info{
      .pApplicationName = info.application_name,
      .applicationVersion = info.application_version,
      .pEngineName = "Wyrmling",
      .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
      .apiVersion = vk::ApiVersion14};

  std::vector<const char *> extensions;
  auto add_extension = [&](const char *name) {
    if (!name || !*name)
      throw std::invalid_argument("Empty Vulkan instance extension name");
    if (std::ranges::find(extensions, std::string_view{name}) ==
        extensions.end())
      extensions.push_back(name);
  };
  for (const char *name : info.required_extensions)
    add_extension(name);

  constexpr const char *validation_layer = "VK_LAYER_KHRONOS_validation";
  if (info.enable_validation) {
    const auto layers = context.enumerateInstanceLayerProperties();
    if (std::ranges::none_of(layers, [](const auto &layer) {
          return std::string_view{layer.layerName.data()} == validation_layer;
        }))
      throw std::runtime_error(
          "Requested VK_LAYER_KHRONOS_validation is unavailable");

    add_extension(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
  }

  const vk::DebugUtilsMessengerCreateInfoEXT debug_info{
      .messageSeverity = Severity::eWarning | Severity::eError,
      .messageType = MessageType::eGeneral | MessageType::eValidation |
                     MessageType::ePerformance,
      .pfnUserCallback = debug_callback};

  const vk::InstanceCreateInfo create_info{
      .pNext = info.enable_validation ? &debug_info : nullptr,
      .pApplicationInfo = &app_info,
      .enabledLayerCount = info.enable_validation ? 1u : 0u,
      .ppEnabledLayerNames =
          info.enable_validation ? &validation_layer : nullptr,
      .enabledExtensionCount = static_cast<std::uint32_t>(extensions.size()),
      .ppEnabledExtensionNames = extensions.data()};

  vk::raii::Instance instance{context, create_info};

  vk::raii::DebugUtilsMessengerEXT messenger{nullptr};
  if (info.enable_validation)
    messenger = vk::raii::DebugUtilsMessengerEXT{instance, debug_info};

  return {std::move(context), std::move(instance), std::move(messenger)};
}

} // namespace wyrmling
