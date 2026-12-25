#pragma once

#include "gpu/GLRenderDevice.h"
#include "graphics/Shader.h"
#include "graphics/ShaderSpecification.h"
#include <cstdint>

namespace lc::graphics {

class ShaderProgram {
public:
  explicit ShaderProgram();
  ~ShaderProgram();

  ShaderProgram(const ShaderProgram &) = delete;
  ShaderProgram &operator=(const ShaderProgram &) = delete;
  ShaderProgram(ShaderProgram &&other) noexcept;
  ShaderProgram &operator=(ShaderProgram &&other) noexcept;

  void attach(Shader &shader);
  void link();
  void bind();
  void unbind();

  unsigned int getNativeHandle();

  void setSpecification(const ShaderSpecification &specification);
  ShaderSpecification getSpecification();

  template <typename T>
  void setField(uint32_t id, lc::graphics::InputType type, const T &value);

private:
  unsigned int m_handle = 0;
  gpu::GlRenderDevice m_glDevice = gpu::GlRenderDevice();
  ShaderSpecification m_specification;
};
} // namespace lc::graphics
