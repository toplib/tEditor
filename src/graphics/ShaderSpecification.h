#pragma once

#include "gpu/GLRenderDevice.h"
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace lc::graphics {
enum class InputType : uint32_t {
  Float = 0,
  Int = 1,
  UInt = 2,
  Bool = 3,

  Vec2 = 10,
  Vec3 = 11,
  Vec4 = 12,
  IVec2 = 13,
  IVec3 = 14,
  IVec4 = 15,
  UVec2 = 16,
  UVec3 = 17,
  UVec4 = 18,

  Mat2 = 30,
  Mat3 = 31,
  Mat4 = 32,

  Sampler2D = 50,
  Sampler3D = 51,
  SamplerCube = 52,
  Sampler2DArray = 53,
  Image2D = 54,

  UniformBuffer = 100,
  StorageBuffer = 101,
};

inline std::string toString(InputType type) {
  switch (type) {
  case InputType::Float:
    return "ShaderInput::Float";
  case InputType::Int:
    return "ShaderInput::Int";
  case InputType::UInt:
    return "ShaderInput::UInt";
  case InputType::Bool:
    return "ShaderInput::Bool";

  case InputType::Vec2:
    return "ShaderInput::Vec2";
  case InputType::Vec3:
    return "ShaderInput::Vec3";
  case InputType::Vec4:
    return "ShaderInput::Vec4";
  case InputType::IVec2:
    return "ShaderInput::IVec2";
  case InputType::IVec3:
    return "ShaderInput::IVec3";
  case InputType::IVec4:
    return "ShaderInput::IVec4";
  case InputType::UVec2:
    return "ShaderInput::UVec2";
  case InputType::UVec3:
    return "ShaderInput::UVec3";
  case InputType::UVec4:
    return "ShaderInput::UVec4";

  case InputType::Mat2:
    return "ShaderInput::Mat2";
  case InputType::Mat3:
    return "ShaderInput::Mat3";
  case InputType::Mat4:
    return "ShaderInput::Mat4";

  case InputType::Sampler2D:
    return "ShaderInput::Sampler2D";
  case InputType::Sampler3D:
    return "ShaderInput::Sampler3D";
  case InputType::SamplerCube:
    return "ShaderInput::SamplerCube";
  case InputType::Sampler2DArray:
    return "ShaderInput::Sampler2DArray";
  case InputType::Image2D:
    return "ShaderInput::Image2D";

  case InputType::UniformBuffer:
    return "ShaderInput::UniformBuffer";
  case InputType::StorageBuffer:
    return "ShaderInput::StorageBuffer";

  default:
    return "Unknown";
  }
}

struct InputId {
  std::string name;
  uint32_t id;
};

struct ShaderInput {
  lc::graphics::InputType type;
  std::function<void(uint32_t, gpu::GlRenderDevice, const void *)> setter;
};

struct ShaderSpecification {
  std::unordered_map<uint32_t, ShaderInput> inputs;
  std::vector<InputId> inputIds;

  // TODO: Add outputs
};
} // namespace lc::graphics
