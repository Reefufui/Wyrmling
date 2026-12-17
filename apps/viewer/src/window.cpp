#include "window.hpp"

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

bool Window::should_close() const {
  return glfwWindowShouldClose(window_.get());
}

} // namespace wyrmling
