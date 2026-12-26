#pragma once

#include <variant>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "math/Transform.h"
#include "rendering/camera/Camera.h"

namespace lc::rendering {

[[nodiscard]] inline glm::mat4 toMatrix(const Perspective &p,
                                        float aspectRatio) {
  return glm::perspective(glm::radians(p.fov), aspectRatio, p.near, p.far);
}

[[nodiscard]] inline glm::mat4 toMatrix(const Orthographic &o,
                                        float aspectRatio) {
  const float halfHeight = o.height * 0.5f;
  const float halfWidth = halfHeight * aspectRatio;
  return glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, o.near,
                    o.far);
}

[[nodiscard]] inline glm::mat4 getViewProjection(const CameraState &cameraState,
                                                 float aspectRatio) {
  const auto &position = cameraState.transform.position;
  const auto &rotation = cameraState.transform.rotation;

  const glm::vec3 cameraPosition(static_cast<float>(position.x),
                                 static_cast<float>(position.y),
                                 static_cast<float>(position.z));

  const glm::quat cameraRotation(
      static_cast<float>(rotation.w), static_cast<float>(rotation.x),
      static_cast<float>(rotation.y), static_cast<float>(rotation.z));

  const glm::mat4 view = glm::mat4_cast(glm::conjugate(cameraRotation)) *
                         glm::translate(glm::mat4(1.0f), -cameraPosition);

  const glm::mat4 projection = std::visit(
      [aspectRatio](const auto &p) { return toMatrix(p, aspectRatio); },
      cameraState.projection);

  return projection * view;
}

} // namespace lc::rendering
