#include "window.hpp"

#include <wyrmling/vulkan/device.hpp>
#include <wyrmling/vulkan/instance.hpp>

#include <spdlog/spdlog.h>

#include <array>

int main() {
  try {
    spdlog::set_pattern("[%T.%e] [%^%l%$] %v");

#ifdef NDEBUG
    spdlog::set_level(spdlog::level::info);
#else
    spdlog::set_level(spdlog::level::debug);
#endif

    wyrmling::GlfwContext glfw_ctx{};

    auto instance_resources = wyrmling::create_instance({
        .enable_validation = true,
        .application_name = "Wyrmling Viewer",
        .required_extensions = glfw_ctx.required_instance_extensions(),
        .application_version = VK_MAKE_API_VERSION(0, 0, 1, 0),
    });

    wyrmling::Window window{};
    auto surface = window.create_surface(instance_resources.instance);

    constexpr std::array required_extensions{
        vk::KHRSwapchainExtensionName,
    };

    auto physical_device = wyrmling::pick_physical_device(
        instance_resources.instance, required_extensions, *surface);

    while (!window.should_close()) {
      glfw_ctx.poll_events();
    }
  } catch (const vk::SystemError &error) {
    spdlog::critical("Vulkan System Error: {}", error.what());
    return EXIT_FAILURE;
  } catch (const std::exception &error) {
    spdlog::critical("{}", error.what());
    return EXIT_FAILURE;
  }

  return 0;
}
