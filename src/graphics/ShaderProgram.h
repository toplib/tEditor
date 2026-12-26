#pragma once

#include "gpu/GLRenderDevice.h"
#include "graphics/Shader.h"
#include "graphics/ShaderSpecification.h"
#include <spdlog/spdlog.h>
#include <vector>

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
  void link(const std::vector<InputKey> &inputs);
  void bind();
  void unbind();

  unsigned int getNativeHandle() const;

  template <typename T> void setField(const InputKey &input, const T &value) {
    const ShaderInputDescriptor *descriptor = m_specification.find(input.name);
    if (!descriptor) {
      spdlog::error("Failed to setField()! Uniform not found: {}", input.name);
      return;
    }

    try {
      shaderBindings.at(input.type)(m_handle, descriptor->id, m_glDevice,
                                    &value);
    } catch (...) {
      spdlog::error("Failed to setField()! Uniform name: {}", input.name);
    }
  }

  ShaderSpecification getSpecification();

private:
  unsigned int m_handle = 0;
  gpu::GlRenderDevice m_glDevice = gpu::GlRenderDevice();
  ShaderSpecification m_specification;

  void buildSpecification(const std::vector<InputKey> &inputs);
};
} // namespace lc::graphics
