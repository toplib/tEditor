#pragma once

#include "gpu/GLRenderDevice.h"
#include <vector>

namespace lc::rendering {
struct Vertex {
  float position[3];
  float texCoord[2];
  float normal[3];
};

struct Mesh_t {
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;
};

class Mesh {
public:
  explicit Mesh();
  ~Mesh();

  Mesh(const Mesh &other) = delete;
  Mesh &operator=(const Mesh &other) = delete;

  Mesh(Mesh &&other) noexcept;
  Mesh &operator=(Mesh &&other) noexcept;

  void setMesh(const Mesh_t &mesh);
  Mesh_t getMesh();

  void build();
  void bind();
  void unbind();

  bool isBuilt() const;

private:
  unsigned int m_VAO = 0;
  unsigned int m_VBO = 0;
  unsigned int m_EBO = 0;

  Mesh_t m_mesh;

  bool m_built = false;

  void cleanup();
  gpu::GlRenderDevice m_glDevice = gpu::GlRenderDevice();
};

} // namespace lc::rendering
