#include "ShaderLibrary.h"
#include <spdlog/spdlog.h>

namespace lc::graphics {

ShaderLibrary::ShaderLibrary() = default;
ShaderLibrary::~ShaderLibrary() = default;

ShaderProgramEntry &ShaderLibrary::fetch(const size_t &id) {
  return m_programs.at(id);
}
size_t ShaderLibrary::add(ShaderProgramEntry &&program) {
  size_t id = m_next++;
  m_programs.emplace(id, std::move(program));
  return id;
}
void ShaderLibrary::remove(const size_t &id) { m_programs.erase(id); }
} // namespace lc::graphics
