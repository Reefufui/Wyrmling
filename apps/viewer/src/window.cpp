#include "window.hpp"

#include <vulkan/vulkan_raii.hpp>

#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>

#include <stdexcept>

namespace wyrmling {

GlfwContext::GlfwContext() {
  glfwSetErrorCallback(error_callback);
  if (!glfwInit()) {
    throw std::runtime_error{"Failed to initialize GLFW."};
  }

  int major, minor, revision;
  glfwGetVersion(&major, &minor, &revision);
  spdlog::info("GLFW {}.{}.{} initialized", major, minor, revision);
}

std::span<const char *const> GlfwContext::required_instance_extensions() const {
  std::uint32_t count{};
  const char **extensions = glfwGetRequiredInstanceExtensions(&count);

  if (!extensions) {
    throw std::runtime_error(
        "Failed to retrieve required Vulkan instance extensions.");
  }

  return {extensions, count};
}

void GlfwContext::poll_events() const { glfwPollEvents(); }

void GlfwContext::error_callback(int code, const char *description) {
  spdlog::error("GLFW error {}: {}", code, description);
}

GlfwContext::~GlfwContext() { glfwTerminate(); }

void Window::WindowDeleter::operator()(GLFWwindow *window) const noexcept {
  glfwDestroyWindow(window);
}

Window::Window() {
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  window_.reset(glfwCreateWindow(1280, 720, "Wyrmling", nullptr, nullptr));
  if (!window_) {
    throw std::runtime_error{"Failed to initialize GLFW window."};
  }
  spdlog::debug("Window created.");
}

vk::raii::SurfaceKHR
Window::create_surface(const vk::raii::Instance &instance) const {
  VkSurfaceKHR surface;
  const VkResult result =
      glfwCreateWindowSurface(*instance, window_.get(), nullptr, &surface);

  if (result != VK_SUCCESS) {
    throw std::runtime_error{
        std::format("Failed to create window surface: {} ({})",
                    vk::to_string(static_cast<vk::Result>(result)),
                    static_cast<int>(result))};
  }
  return vk::raii::SurfaceKHR(instance, surface);
}

bool Window::should_close() const {
  return glfwWindowShouldClose(window_.get());
}

} // namespace wyrmling
