#include "Shader.h"
#include "graphics/ShaderType.h"
#include <format>
#include <glad/gl.h>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace lc::graphics {
Shader::Shader(const std::string &source, const ShaderType &type) {
  m_shader = glCreateShader(toGLType(type));
  const char *shaderSrc = source.c_str();
  glShaderSource(m_shader, 1, &shaderSrc, NULL);
  glCompileShader(m_shader);

  int success = 0;
  char log[512] = "";
  glGetShaderiv(m_shader, GL_COMPILE_STATUS, &success);

  if (!success) {
    std::string shaderType = toString(type);
    glGetShaderInfoLog(m_shader, 512, NULL, log);
    spdlog::error("Failed to compile {}. Error: {}", shaderType, log);
    throw std::runtime_error(std::format("Failed to compile {}", shaderType));
  }
}

Shader::~Shader() { glDeleteShader(m_shader); }

unsigned int Shader::getNativeHandle() { return m_shader; }
} // namespace lc::graphics
