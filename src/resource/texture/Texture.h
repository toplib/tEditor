#pragma once

#include "gpu/GLRenderDevice.h"
#include "resource/Resource.h"
#include "resource/ResourceManager.h"
#include <filesystem>

namespace lc::resources {

struct TextureParameters {
  std::filesystem::path path;
  int width;
  int height;
  int channels;
  bool HDR;

  lc::gpu::TextureWrapMode textureWrapModeS;
  lc::gpu::TextureWrapMode textureWrapModeT;
  lc::gpu::MinFilterMode minFilterMode;
  lc::gpu::MagFilterMode magFilterMode;
};

class Texture : public resources::Resource {
public:
  explicit Texture(const std::filesystem::path &path,
                   const TextureParameters &parameters);
  ~Texture() override;

  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;
  Texture(Texture &&) = delete;
  Texture &operator=(Texture &&) = delete;

  void bind(unsigned int slot = 0);
  void unbind();

  void setParameters(const TextureParameters &parameters);
  TextureParameters getParameters() { return m_parameters; };

  unsigned int nativeHandle() { return m_handle; }

private:
  unsigned int m_handle = 0;
  TextureParameters m_parameters;
  gpu::GlRenderDevice m_glDevice;

  void build();
  void cleanup();

  friend class resources::ResourceManger;
};

} // namespace lc::resources
