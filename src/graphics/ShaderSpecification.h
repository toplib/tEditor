#pragma once

#include "gpu/GLRenderDevice.h"
#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "glm/gtc/type_ptr.hpp"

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

struct ShaderInputDescriptor {
  uint32_t id;
  std::string name;
  InputType type;
};

using UniformSetter = void (*)(uint32_t, int32_t, gpu::GlRenderDevice &,
                               const void *);
inline const std::unordered_map<InputType, UniformSetter> shaderBindings =
    {
        {InputType::Float,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1f(p, l, *static_cast<const float *>(v));
         }},
        {InputType::Int,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(p, l, *static_cast<const int32_t *>(v));
         }},
        {InputType::UInt,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1ui(p, l, *static_cast<const uint32_t *>(v));
         }},
        {InputType::Bool,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(p, l,
                                     *static_cast<const bool *>(v) ? 1 : 0);
         }},
        {InputType::Vec2,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::vec2 *>(v);
           glDevice.programUniform2f(p, l, x.x, x.y);
         }},
        {InputType::Vec3,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::vec3 *>(v);
           glDevice.programUniform3f(p, l, x.x, x.y, x.z);
         }},
        {InputType::Vec4,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::vec4 *>(v);
           glDevice.programUniform4f(p, l, x.x, x.y, x.z, x.w);
         }},
        {InputType::IVec2,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::ivec2 *>(v);
           glDevice.programUniform2i(p, l, x.x, x.y);
         }},
        {InputType::IVec3,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::ivec3 *>(v);
           glDevice.programUniform3i(p, l, x.x, x.y, x.z);
         }},
        {InputType::IVec4,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::ivec4 *>(v);
           glDevice.programUniform4i(p, l, x.x, x.y, x.z, x.w);
         }},
        {InputType::UVec2,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::uvec2 *>(v);
           glDevice.programUniform2ui(p, l, x.x, x.y);
         }},
        {InputType::UVec3,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::uvec3 *>(v);
           glDevice.programUniform3ui(p, l, x.x, x.y, x.z);
         }},
        {InputType::UVec4,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           auto &x = *static_cast<const glm::uvec4 *>(v);
           glDevice.programUniform4ui(p, l, x.x, x.y, x.z, x.w);
         }},
        {InputType::Mat2,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniformMatrix2fv(
               p, l, 1, false,
               glm::value_ptr(*static_cast<const glm::mat2 *>(v)));
         }},
        {InputType::Mat3,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniformMatrix3fv(
               p, l, 1, false,
               glm::value_ptr(*static_cast<const glm::mat3 *>(v)));
         }},
        {InputType::Mat4,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniformMatrix4fv(
               p, l, 1, false,
               glm::value_ptr(*static_cast<const glm::mat4 *>(v)));
         }},
        {InputType::Sampler2D,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(
               p, l, static_cast<int>(*static_cast<const uint32_t *>(v)));
         }},
        {InputType::Sampler3D,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(
               p, l, static_cast<int>(*static_cast<const uint32_t *>(v)));
         }},
        {InputType::SamplerCube,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(
               p, l, static_cast<int>(*static_cast<const uint32_t *>(v)));
         }},
        {InputType::Sampler2DArray,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(
               p, l, static_cast<int>(*static_cast<const uint32_t *>(v)));
         }},
        {InputType::Image2D,
         [](uint32_t p, int32_t l, lc::gpu::GlRenderDevice &glDevice,
            const void *v) {
           glDevice.programUniform1i(
               p, l, static_cast<int>(*static_cast<const uint32_t *>(v)));
         }},
};

struct ShaderSpecification {
  // TODO: Add outputs
  std::vector<ShaderInputDescriptor> inputs;

  [[nodiscard]] const ShaderInputDescriptor *find(std::string_view name) const {
    for (const ShaderInputDescriptor &input : inputs)
      if (input.name == name)
        return &input;
    return nullptr;
  }
};

struct InputKey {
  std::string name;
  lc::graphics::InputType type;
};
} // namespace lc::graphics
