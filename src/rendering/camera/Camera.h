#pragma once

#include "math/Transform.h"
#include <variant>

namespace lc::rendering {

struct Perspective {
  float fov = 60.0f;
  float near = 0.1f;
  float far = 1000.0f;
};

struct Orthographic {
  float height = 10.0f;
  float near = 0.1f;
  float far = 1000.0f;
};

using Projection = std::variant<Perspective, Orthographic>;

struct CameraState {
  math::Transform transform{};
  Projection projection = Perspective{};
};

// TODO: Implement camera manager to handle all the cameras

class Camera {
public:
  explicit Camera(const CameraState &state);
  ~Camera() = default;

  [[nodiscard]] const CameraState &getState() const { return m_state; }
  [[nodiscard]] math::Transform &getTransform() { return m_state.transform; }

  void setProjection(const Perspective &perspective);
  void setProjection(const Orthographic &orthographic);

private:
  CameraState m_state;
};

} // namespace lc::rendering
