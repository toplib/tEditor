#include "ShaderProgram.h"
#include "gpu/GLRenderDevice.h"
#include "graphics/ShaderSpecification.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <spdlog/spdlog.h>
#include <stdexcept>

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

void ShaderProgram::link() {
  m_glDevice.linkProgram(m_handle);

  int success;
  m_glDevice.getProgramiv(m_handle, gpu::ProgramParameter::LinkStatus, success);
  if (!success) {
    char infoLog[512];
    m_glDevice.getProgramInfoLog(m_handle, 512, infoLog);
    spdlog::error("Failed to link shader program: {}", infoLog);
    throw std::runtime_error("Failed to link shader program");
  }
}

void ShaderProgram::bind() { m_glDevice.useProgram(m_handle); }

void ShaderProgram::unbind() { m_glDevice.useProgram(0); }

unsigned int ShaderProgram::getNativeHandle() { return m_handle; }

void ShaderProgram::setSpecification(const ShaderSpecification &specification) {
  m_specification = specification;
}

ShaderSpecification ShaderProgram::getSpecification() {
  return m_specification;
}

template <typename T>
void ShaderProgram::setField(uint32_t id, lc::graphics::InputType type,
                             const T &value) {
  auto it = m_specification.inputs.find(id);
  if (it == m_specification.inputs.end()) {
    spdlog::error("Failed to set field due invalid id. Not found. ID: {}", id);
    throw std::runtime_error("Failed to set field due invalid id. Not found");
  }
  if (it->second.type != type) {
    spdlog::error("Failed to set field due invalid type. Type mismatch. ID: {}",
                  id);
    throw std::runtime_error(
        "Failed to set field due invalid type. Type mismatch");
  }

  it->second.setter(id, m_glDevice, &value);
}

} // namespace lc::graphics
