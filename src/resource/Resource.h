#pragma once

#include <filesystem>
#include <typeindex>

namespace lc::resources {
class Resource {
public:
  virtual ~Resource() = default;

  const std::filesystem::path &getPath() { return m_path; }
  std::type_index getType() const { return m_type; }

protected:
  void setMeta(std::filesystem::path path, std::type_index type) {
    m_path = path;
    m_type = type;
  }

private:
  std::filesystem::path m_path;
  std::type_index m_type = typeid(void);
};
} // namespace lc::resources
