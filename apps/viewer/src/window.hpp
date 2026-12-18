#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <memory>
#include <span>

struct GLFWwindow;

namespace wyrmling {

class GlfwContext {
public:
  GlfwContext();
  GlfwContext(GlfwContext &&) = delete;
  GlfwContext(const GlfwContext &) = delete;
  GlfwContext &operator=(GlfwContext &&) = delete;
  GlfwContext &operator=(const GlfwContext &) = delete;
  ~GlfwContext();

  [[nodiscard]] std::span<const char *const>
  required_instance_extensions() const;

  void poll_events() const;

private:
  static void error_callback(int code, const char *description);
};

class Window {
public:
  Window();
  Window(Window &&) = delete;
  Window(const Window &) = delete;
  Window &operator=(Window &&) = delete;
  Window &operator=(const Window &) = delete;

  [[nodiscard]] vk::raii::SurfaceKHR
  create_surface(const vk::raii::Instance &instance) const;

  [[nodiscard]] bool should_close() const;

private:
  struct WindowDeleter {
    void operator()(GLFWwindow *window) const noexcept;
  };

  using WindowHandle = std::unique_ptr<GLFWwindow, WindowDeleter>;

  WindowHandle window_;
};

} // namespace wyrmling
