#include "Camera.h"

namespace lc::rendering {

Camera::Camera(const CameraState &state) : m_state(state) {}

void Camera::setProjection(const Perspective &projection) {
  m_state.projection = projection;
}

void Camera::setProjection(const Orthographic &projection) {
  m_state.projection = projection;
}

} // namespace lc::rendering
