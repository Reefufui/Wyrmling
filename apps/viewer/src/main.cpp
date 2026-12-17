#include "window.hpp"

#include <spdlog/spdlog.h>

int main() {
  try {
    spdlog::set_pattern("[%T.%e] [%^%l%$] %v");

#ifdef NDEBUG
    spdlog::set_level(spdlog::level::info);
#else
    spdlog::set_level(spdlog::level::debug);
#endif

    wyrmling::GlfwContext glfw_ctx{};
    wyrmling::Window window{};
    while (!window.should_close()) {
      glfw_ctx.poll_events();
    }
  } catch (const std::exception &error) {
    spdlog::critical("{}", error.what());
    return EXIT_FAILURE;
  }

  return 0;
}
