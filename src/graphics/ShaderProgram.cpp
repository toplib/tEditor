#include "ShaderProgram.h"
#include "glad/gl.h"
#include "gpu/GLRenderDevice.h"
#include "graphics/ShaderSpecification.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <spdlog/spdlog.h>
#include <stdexcept>
#include <vector>

namespace lc::graphics {

ShaderProgram::ShaderProgram() {
  m_handle = m_glDevice.createProgram();
  if (!m_handle) {
    spdlog::error("Cannot create OpenGL Shader program!");
    throw std::runtime_error("Cannot create OpenGL Shader program");
  }
};
ShaderProgram::~ShaderProgram() {
  if (m_handle) {
    m_glDevice.deleteProgram(m_handle);
  }
}

ShaderProgram::ShaderProgram(ShaderProgram &&other) noexcept
    : m_handle(other.m_handle) {
  other.m_handle = 0;
}

ShaderProgram &ShaderProgram::operator=(ShaderProgram &&other) noexcept {
  if (this != &other) {
    if (m_handle != 0) {
      m_glDevice.deleteProgram(m_handle);
    }
    m_handle = other.m_handle;
    other.m_handle = 0;
  }
  return *this;
}

void ShaderProgram::attach(Shader &shader) {
  m_glDevice.attachShader(m_handle, shader.getNativeHandle());
}

void ShaderProgram::link(const std::vector<InputKey> &inputs) {
  m_glDevice.linkProgram(m_handle);

  int success;
  m_glDevice.getProgramiv(m_handle, gpu::ProgramParameter::LinkStatus, success);
  if (!success) {
    char infoLog[512];
    m_glDevice.getProgramInfoLog(m_handle, 512, infoLog);
    spdlog::error("Failed to link shader program: {}", infoLog);
    throw std::runtime_error("Failed to link shader program");
  }

  buildSpecification(inputs);
}

void ShaderProgram::bind() { m_glDevice.useProgram(m_handle); }

void ShaderProgram::unbind() { m_glDevice.useProgram(0); }

unsigned int ShaderProgram::getNativeHandle() { return m_handle; }

void ShaderProgram::buildSpecification(const std::vector<InputKey> &inputs) {
  ShaderSpecification specification = {};
  for (const InputKey &inputKey : inputs) {
    uint32_t id = glGetUniformLocation(m_handle, inputKey.name.c_str());
    specification.inputs.push_back(
        {.id = id, .name = inputKey.name, .type = inputKey.type});
  }
  m_specification = specification;
}

ShaderSpecification ShaderProgram::getSpecification() {
  return m_specification;
}
} // namespace lc::graphics
