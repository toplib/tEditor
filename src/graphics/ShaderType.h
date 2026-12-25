#pragma once

#include "glad/gl.h"
#include <string>

namespace lc::graphics {
enum class ShaderType { Vertex, Fragment };

inline std::string toString(ShaderType type) {
  switch (type) {
  case ShaderType::Vertex:
    return "ShaderType::Vertex";
  case ShaderType::Fragment:
    return "ShaderType::Fragment";
  default:
    return "Unknown";
  }
}
inline unsigned int toGLType(ShaderType type) {
  switch (type) {
  case ShaderType::Vertex:
    return GL_VERTEX_SHADER;
  case ShaderType::Fragment:
    return GL_FRAGMENT_SHADER;
  default:
    return 0;
  }
}
} // namespace lc::graphics
