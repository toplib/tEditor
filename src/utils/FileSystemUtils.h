#pragma once

#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace lc::utils {
inline std::string readFile(const std::filesystem::path &path) {
  std::ifstream stream(path);
  if (!stream.is_open()) {
    throw std::runtime_error("Failed to open file");
  }

  std::string content((std::istreambuf_iterator<char>(stream)),
                      std::istreambuf_iterator<char>());
  return content;
}
} // namespace lc::utils
