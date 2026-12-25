#pragma once
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace lc::platform {

class GlfwContext {
public:
  GlfwContext() {
    if (!glfwInit()) {
      spdlog::error("Failed to initialize GLFW");
      throw std::runtime_error("Failed to initialize GLFW");
    }
    spdlog::info("GLFW initialized");
  }

  ~GlfwContext() {
    glfwTerminate();
    spdlog::info("GLFW terminated");
  }

  GlfwContext(const GlfwContext &) = delete;
  GlfwContext &operator=(const GlfwContext &) = delete;
  GlfwContext(GlfwContext &&) = delete;
  GlfwContext &operator=(GlfwContext &&) = delete;
};

} // namespace lc::platform
