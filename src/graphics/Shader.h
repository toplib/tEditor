#pragma once
#include "graphics/ShaderType.h"

namespace lc::graphics {

class Shader {
public:
  explicit Shader(const std::string &shaderSource, const ShaderType &type);
  ~Shader();

  Shader(const Shader &) = delete;
  Shader &operator=(const Shader &) = delete;
  Shader(Shader &&) = delete;
  Shader &operator=(Shader &&) = delete;

  unsigned int getNativeHandle();

private:
  unsigned int m_shader = 0;
};
} // namespace lc::graphics
