#pragma once

namespace lc::math {
struct Vector3 {
  double x = 0;
  double y = 0;
  double z = 0;
};
struct Quaternion {
  double w = 1;
  double x = 0;
  double y = 0;
  double z = 0;
};
struct Transform {
  Vector3 position;
  Quaternion rotation;
  Vector3 scale{.x = 1, .y = 1, .z = 1};
};
} // namespace lc::math
