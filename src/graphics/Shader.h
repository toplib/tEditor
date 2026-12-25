#pragma once
#include "gpu/GLRenderDevice.h"
#include <string>

namespace lc::graphics {

class Shader {
public:
  explicit Shader(const std::string &source, const lc::gpu::ShaderType &type);
  ~Shader();

  Shader(const Shader &) = delete;
  Shader &operator=(const Shader &) = delete;
  Shader(Shader &&) = delete;
  Shader &operator=(Shader &&) = delete;

  unsigned int getNativeHandle();

private:
  gpu::GlRenderDevice m_glDevice = lc::gpu::GlRenderDevice();
  unsigned int m_shader = 0;
};
} // namespace lc::graphics
