#pragma once

#include "graphics/ShaderProgram.h"
#include "graphics/ShaderSpecification.h"
#include <unordered_map>

namespace lc::graphics {

struct ShaderProgramEntry {
  ShaderProgram shaderProgram;
  ShaderSpecification shaderSpecification;
};

class ShaderLibrary {
public:
  explicit ShaderLibrary();
  ~ShaderLibrary();

  ShaderLibrary(const ShaderLibrary &) = delete;
  ShaderLibrary &operator=(const ShaderLibrary &) = delete;
  ShaderLibrary(ShaderLibrary &&) = delete;
  ShaderLibrary &operator=(ShaderLibrary &&) = delete;

  ShaderProgramEntry &fetch(const size_t &id);
  size_t add(ShaderProgramEntry &&program);
  void remove(const size_t &id);

private:
  std::unordered_map<size_t, ShaderProgramEntry> m_programs;
  size_t m_next = 0;
};
} // namespace lc::graphics
