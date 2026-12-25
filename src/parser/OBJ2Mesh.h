#pragma once

#include "rendering/mesh/Mesh.h"
#include "utils/StringUtils.h"
#include <cstddef>
#include <functional>
#include <spdlog/spdlog.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace lc::parser {
inline rendering::Mesh parseObj(const std::string &source) {
  struct Vertex {
    float x, y, z;
  };
  struct VertexTexture {
    float u, v;
  };
  struct Normal {
    float x, y, z;
  };
  struct FaceCorner {
    int vertex = -1;
    int texture = -1;
    int normal = -1;
  };
  struct CornerKey {
    int vertex;
    int texture;
    int normal;

    bool operator==(const CornerKey &other) const {
      return vertex == other.vertex && texture == other.texture &&
             normal == other.normal;
    }
  };
  struct CornerKeyHash {
    std::size_t operator()(const CornerKey &key) const noexcept {
      std::size_t h = std::hash<int>{}(key.vertex);
      h ^= std::hash<int>{}(key.texture) + 0x9e3779b9 + (h << 6) + (h >> 2);
      h ^= std::hash<int>{}(key.normal) + 0x9e3779b9 + (h << 6) + (h >> 2);
      return h;
    }
  };

  std::vector<Vertex> vertices;
  std::vector<VertexTexture> vertexTextures;
  std::vector<Normal> normals;

  std::vector<rendering::Vertex> m_vertices;
  std::vector<unsigned int> m_indices;
  std::unordered_map<CornerKey, unsigned int, CornerKeyHash> vertexCache;

  auto resolveIndex = [](int raw, std::size_t count, const char *name) -> int {
    if (raw == 0) {
      throw std::runtime_error(
          std::string("Failed to parse .obj mesh: invalid ") + name +
          " index 0");
    }
    const int index = raw > 0 ? raw - 1 : static_cast<int>(count) + raw;
    if (index < 0 || static_cast<std::size_t>(index) >= count) {
      throw std::runtime_error(std::string("Failed to parse .obj mesh: ") +
                               name + " index out of range");
    }
    return index;
  };

  auto getVertexIndex = [&](const FaceCorner &corner) -> unsigned int {
    const CornerKey key{corner.vertex, corner.texture, corner.normal};
    const auto it = vertexCache.find(key);
    if (it != vertexCache.end()) {
      return it->second;
    }

    rendering::Vertex vertex{};
    const Vertex &position = vertices[corner.vertex];
    vertex.position[0] = position.x;
    vertex.position[1] = position.y;
    vertex.position[2] = position.z;

    if (corner.texture >= 0) {
      const VertexTexture &texture = vertexTextures[corner.texture];
      vertex.texCoord[0] = texture.u;
      vertex.texCoord[1] = texture.v;
    } else {
      vertex.texCoord[0] = 0.0f;
      vertex.texCoord[1] = 0.0f;
    }

    if (corner.normal >= 0) {
      const Normal &normal = normals[corner.normal];
      vertex.normal[0] = normal.x;
      vertex.normal[1] = normal.y;
      vertex.normal[2] = normal.z;
    } else {
      vertex.normal[0] = 0.0f;
      vertex.normal[1] = 0.0f;
      vertex.normal[2] = 1.0f;
    }

    const unsigned int index = static_cast<unsigned int>(m_vertices.size());
    m_vertices.push_back(vertex);
    vertexCache.emplace(key, index);
    return index;
  };

  std::istringstream stream(source);
  std::string line;

  while (std::getline(stream, line)) {
    const auto comment = line.find('#');
    if (comment != std::string::npos) {
      line.erase(comment);
    }
    lc::utils::trim(line);

    if (line.empty()) {
      continue;
    }

    std::istringstream ss(line);
    std::string token;
    std::vector<std::string> tokens;

    while (ss >> token) {
      tokens.push_back(token);
    }

    if (tokens.size() < 1) {
      spdlog::error("Failed to parse .obj mesh due invalid tokens.size()");
      throw std::runtime_error(
          "Failed to parse .obj mesh due invalid tokens.size()");
    }
    if (tokens[0] == "v") {
      if (tokens.size() < 4) {
        spdlog::error("Failed to parse .obj mesh due invalid vertex count.");
        throw std::runtime_error(
            "Failed to parse .obj mesh due invalid vertex count");
      }
      Vertex vertex;
      vertex.x = std::stof(tokens[1]);
      vertex.y = std::stof(tokens[2]);
      vertex.z = std::stof(tokens[3]);
      vertices.push_back(vertex);
    } else if (tokens[0] == "vt") {
      if (tokens.size() < 2) {
        spdlog::error("Failed to parse .obj mesh due invalid texture count.");
        throw std::runtime_error(
            "Failed to parse .obj mesh due invalid texture count");
      }
      VertexTexture vertexTexture;
      vertexTexture.u = std::stof(tokens[1]);
      vertexTexture.v = tokens.size() >= 3 ? std::stof(tokens[2]) : 0.0f;
      vertexTextures.push_back(vertexTexture);
    } else if (tokens[0] == "vn") {
      if (tokens.size() < 4) {
        spdlog::error("Failed to parse .obj mesh due invalid normal count.");
        throw std::runtime_error(
            "Failed to parse .obj mesh due invalid normal count");
      }
      Normal normal;
      normal.x = std::stof(tokens[1]);
      normal.y = std::stof(tokens[2]);
      normal.z = std::stof(tokens[3]);
      normals.push_back(normal);
    } else if (tokens[0] == "f") {
      if (tokens.size() < 4) {
        spdlog::error(
            "Failed to parse .obj mesh: face needs at least 3 vertices.");
        throw std::runtime_error(
            "Failed to parse .obj mesh: face needs at least 3 vertices");
      }

      std::vector<FaceCorner> face;
      face.reserve(tokens.size() - 1);

      for (size_t i = 1; i < tokens.size(); i++) {
        std::string v;
        std::string vt;
        std::string vn;
        std::istringstream fs(tokens[i]);
        std::getline(fs, v, '/');
        std::getline(fs, vt, '/');
        std::getline(fs, vn, '/');

        FaceCorner corner;
        try {
          corner.vertex = resolveIndex(std::stoi(v), vertices.size(), "vertex");
          if (!vt.empty()) {
            corner.texture =
                resolveIndex(std::stoi(vt), vertexTextures.size(), "texture");
          }
          if (!vn.empty()) {
            corner.normal =
                resolveIndex(std::stoi(vn), normals.size(), "normal");
          }
        } catch (const std::exception &e) {
          spdlog::error("Failed to parse .obj face '{}': {}", tokens[i],
                        e.what());
          throw;
        }
        face.push_back(corner);
      }

      for (size_t i = 1; i + 1 < face.size(); i++) {
        m_indices.push_back(getVertexIndex(face[0]));
        m_indices.push_back(getVertexIndex(face[i]));
        m_indices.push_back(getVertexIndex(face[i + 1]));
      }
    }
  }

  rendering::Mesh mesh;
  mesh.setMesh(rendering::Mesh_t{m_vertices, m_indices});
  return mesh;
}
} // namespace lc::parser
