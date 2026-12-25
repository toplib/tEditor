#include "Mesh.h"
#include "gpu/GLRenderDevice.h"
#include <utility>

namespace lc::rendering {

Mesh::Mesh() {}

Mesh::~Mesh() {
  if (isBuilt())
    cleanup();
}

Mesh::Mesh(Mesh &&other) noexcept
    : m_VAO(std::exchange(other.m_VAO, 0)),
      m_VBO(std::exchange(other.m_VBO, 0)),
      m_EBO(std::exchange(other.m_EBO, 0)), m_mesh(std::move(other.m_mesh)),
      m_built(std::exchange(other.m_built, false)) {}

Mesh &Mesh::operator=(Mesh &&other) noexcept {
  if (this == &other)
    return *this;

  if (isBuilt())
    cleanup();

  m_VAO = std::exchange(other.m_VAO, 0);
  m_VBO = std::exchange(other.m_VBO, 0);
  m_EBO = std::exchange(other.m_EBO, 0);
  m_mesh = std::move(other.m_mesh);
  m_built = std::exchange(other.m_built, false);
  return *this;
}

void Mesh::build() {
  if (m_built)
    cleanup();

  m_glDevice.genVertexArrays(1, m_VAO);
  m_glDevice.genBuffers(1, m_VBO);
  m_glDevice.genBuffers(1, m_EBO);

  m_glDevice.bindVertexArray(m_VAO);

  m_glDevice.bindBuffer(gpu::BufferTarget::Array, m_VBO);
  m_glDevice.bufferData(gpu::BufferTarget::Array,
                        m_mesh.vertices.size() * sizeof(Vertex),
                        m_mesh.vertices.data(), gpu::BufferUsage::StaticDraw);

  m_glDevice.bindBuffer(gpu::BufferTarget::ElementArray, m_EBO);
  m_glDevice.bufferData(gpu::BufferTarget::ElementArray,
                        m_mesh.indices.size() * sizeof(unsigned int),
                        m_mesh.indices.data(), gpu::BufferUsage::StaticDraw);

  // TODO: Move this to mesh configuration or somewhere else

  m_glDevice.vertexAttribPointer(0, 3, gpu::VertexAttribType::Float, false,
                                 sizeof(Vertex),
                                 (void *)offsetof(Vertex, position));
  m_glDevice.enableVertexAttribArray(0);

  m_glDevice.vertexAttribPointer(1, 2, gpu::VertexAttribType::Float, false,
                                 sizeof(Vertex),
                                 (void *)offsetof(Vertex, texCoord));
  m_glDevice.enableVertexAttribArray(1);

  m_glDevice.vertexAttribPointer(2, 3, gpu::VertexAttribType::Float, false,
                                 sizeof(Vertex),
                                 (void *)offsetof(Vertex, normal));
  m_glDevice.enableVertexAttribArray(2);

  unsigned int vao = 0;
  m_glDevice.bindVertexArray(vao);
  m_built = true;
}
void Mesh::setMesh(const Mesh_t &mesh) { m_mesh = mesh; }
Mesh_t Mesh::getMesh() { return m_mesh; }

void Mesh::bind() { m_glDevice.bindVertexArray(m_VAO); }
void Mesh::unbind() {
  unsigned int vao = 0;
  m_glDevice.bindVertexArray(vao);
}

bool Mesh::isBuilt() const { return m_built; }

void Mesh::cleanup() {
  if (m_VBO != 0) {
    m_glDevice.deleteBuffers(1, m_VBO);
    m_VBO = 0;
  }
  if (m_EBO != 0) {
    m_glDevice.deleteBuffers(1, m_EBO);
    m_EBO = 0;
  }
  if (m_VAO != 0) {
    m_glDevice.deleteVertexArrays(1, m_VAO);
    m_VAO = 0;
  }
  m_built = false;
}

} // namespace lc::rendering
