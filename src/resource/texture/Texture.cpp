#include "Texture.h"
#include "gpu/GLRenderDevice.h"
#include <format>
#include <spdlog/spdlog.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace lc::resources {
Texture::Texture(const std::filesystem::path &path,
                 const TextureParameters &parameters) {
  m_parameters = parameters;
  m_parameters.path = path;
  build();
}
Texture::~Texture() { cleanup(); }

void Texture::bind(unsigned int slot) {
  m_glDevice.setActiveTexture(slot);
  m_glDevice.bindTexture(gpu::TextureTarget::Texture2D, m_handle);
}
void Texture::unbind() {
  unsigned int texture = 0;
  m_glDevice.bindTexture(gpu::TextureTarget::Texture2D, texture);
}

void Texture::setParameters(const TextureParameters &parameters) {
  m_parameters = parameters;
  build();
}

void Texture::build() {
  if (m_handle) {
    cleanup();
  }
  m_glDevice.genTextures(1, m_handle);
  m_glDevice.bindTexture(gpu::TextureTarget::Texture2D, m_handle);
  m_glDevice.setTextureParameter(gpu::TextureTarget::Texture2D,
                                 gpu::TextureParameter::WrapS,
                                 m_parameters.textureWrapModeS);
  m_glDevice.setTextureParameter(gpu::TextureTarget::Texture2D,
                                 gpu::TextureParameter::WrapT,
                                 m_parameters.textureWrapModeT);
  m_glDevice.setTextureParameter(gpu::TextureTarget::Texture2D,
                                 gpu::TextureParameter::MinFilter,
                                 m_parameters.minFilterMode);
  m_glDevice.setTextureParameter(gpu::TextureTarget::Texture2D,
                                 gpu::TextureParameter::MagFilter,
                                 m_parameters.magFilterMode);

  stbi_set_flip_vertically_on_load(true);
  unsigned char *data =
      stbi_load(m_parameters.path.c_str(), &m_parameters.width,
                &m_parameters.height, &m_parameters.channels, 0);

  if (data) {
    m_glDevice.texImage2D(
        lc::gpu::TextureTarget::Texture2D, 0,
        (m_parameters.channels == 3) ? lc::gpu::TextureInternalFormat::RGB
                                     : lc::gpu::TextureInternalFormat::RGBA,
        m_parameters.width, m_parameters.height, 0, lc::gpu::PixelFormat::RGB,
        lc::gpu::PixelType::UnsignedByte, data);
    m_glDevice.generateMipmap(gpu::TextureTarget::Texture2D);
  } else {
    cleanup();
    stbi_image_free(data);
    throw std::runtime_error(
        std::format("Failed to load texture: {}", m_parameters.path.string()));
  }

  stbi_image_free(data);
}

void Texture::cleanup() { m_glDevice.deleteTextures(1, m_handle); }

} // namespace lc::resources
