#include "Shader.h"
#include <format>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace lc::graphics {
Shader::Shader(const std::string &source, const lc::gpu::ShaderType &type) {
  m_shader = m_glDevice.createShader(type);
  m_glDevice.shaderSource(m_shader, 1, source, 0);
  m_glDevice.compileShader(m_shader);

  int success = 0;
  char log[512] = "";
  m_glDevice.getShaderiv(m_shader, lc::gpu::ShaderParameter::CompileStatus,
                         success);

  if (!success) {
    std::string shaderType = lc::gpu::toString(type);
    m_glDevice.getShaderInfoLog(m_shader, 512, log);
    spdlog::error("Failed to compile {}. Error: {}", shaderType, log);
    throw std::runtime_error(std::format("Failed to compile {}", shaderType));
  }
}

Shader::~Shader() { m_glDevice.deleteShader(m_shader); }

unsigned int Shader::getNativeHandle() { return m_shader; }
} // namespace lc::graphics
