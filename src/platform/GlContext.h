#pragma once
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace lc::platform {

class GlContext {
public:
  GlContext() {
    if (!gladLoadGL(glfwGetProcAddress)) {
      spdlog::error("Failed to initialize GLAD");
      throw std::runtime_error("Failed to initialize GLAD");
    }
    spdlog::info("GLAD initialized");
  }

  ~GlContext() { spdlog::info("GLAD terminated"); }

  GlContext(const GlContext &) = delete;
  GlContext &operator=(const GlContext &) = delete;
  GlContext(GlContext &&) = delete;
  GlContext &operator=(GlContext &&) = delete;
};

} // namespace lc::platform
