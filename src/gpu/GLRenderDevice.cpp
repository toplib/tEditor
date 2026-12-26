#include "GLRenderDevice.h"
#include "glad/gl.h"
#include <cstddef>

namespace lc::gpu {

GlRenderDevice::GlRenderDevice() = default;
GlRenderDevice::~GlRenderDevice() = default;

void GlRenderDevice::setViewport(const Viewport &viewport) {
  if (m_viewport == viewport)
    return;
  glViewport(viewport.x, viewport.y, viewport.width, viewport.height);
  m_viewport = viewport;
}

void GlRenderDevice::setClearColor(const Color &color) {
  if (m_clearColor == color)
    return;
  glClearColor(color.r, color.g, color.b, color.a);
  m_clearColor = color;
}

void GlRenderDevice::clear(ClearFlags flags) {
  glClear(static_cast<GLbitfield>(flags));
}

void GlRenderDevice::genVertexArrays(size_t n, unsigned int &vao) {
  glGenVertexArrays(n, &vao);
}

void GlRenderDevice::bindVertexArray(unsigned int &vao) {
  glBindVertexArray(vao);
}

void GlRenderDevice::genBuffers(size_t n, unsigned int &buf) {
  glGenBuffers(n, &buf);
}

void GlRenderDevice::bindBuffer(BufferTarget target, unsigned int buffer) {
  glBindBuffer(static_cast<GLenum>(target), buffer);
}

void GlRenderDevice::bufferData(BufferTarget target, size_t size,
                                const void *data, BufferUsage usage) {
  glBufferData(static_cast<GLenum>(target), static_cast<GLsizeiptr>(size), data,
               static_cast<GLenum>(usage));
}

void GlRenderDevice::deleteBuffers(size_t n, unsigned int &buf) {
  glDeleteBuffers(n, &buf);
}

void GlRenderDevice::deleteVertexArrays(size_t n, unsigned int &buf) {
  glDeleteVertexArrays(n, &buf);
}

void GlRenderDevice::vertexAttribPointer(unsigned int index, int size,
                                         VertexAttribType type, bool normalized,
                                         size_t stride, const void *pointer) {
  glVertexAttribPointer(index, size, static_cast<GLenum>(type),
                        normalized ? GL_TRUE : GL_FALSE,
                        static_cast<GLsizei>(stride), pointer);
}

void GlRenderDevice::enableVertexAttribArray(unsigned int index) {
  glEnableVertexAttribArray(index);
}

unsigned int GlRenderDevice::createShader(const ShaderType &type) {
  return glCreateShader(static_cast<GLenum>(type));
}

void GlRenderDevice::deleteShader(unsigned int shader) {
  glDeleteShader(shader);
}

void GlRenderDevice::compileShader(unsigned int shader) {
  glCompileShader(shader);
}

void GlRenderDevice::shaderSource(GLuint shader, size_t count,
                                  const std::string &source, size_t length) {
  const char *str = source.c_str();
  GLint len = static_cast<GLint>(length);
  glShaderSource(shader, count, &str, length == 0 ? nullptr : &len);
}

void GlRenderDevice::getShaderiv(unsigned int shader, ShaderParameter pname,
                                 int &params) {
  glGetShaderiv(shader, static_cast<GLenum>(pname), &params);
}

void GlRenderDevice::getShaderInfoLog(unsigned int shader, size_t maxLength,
                                      char *infoLog) {
  glGetShaderInfoLog(shader, static_cast<GLsizei>(maxLength), nullptr, infoLog);
}

unsigned int GlRenderDevice::createProgram() { return glCreateProgram(); }

void GlRenderDevice::deleteProgram(unsigned int id) { glDeleteProgram(id); }

void GlRenderDevice::attachShader(unsigned int program, unsigned int shader) {
  glAttachShader(program, shader);
}

void GlRenderDevice::linkProgram(unsigned int program) {
  glLinkProgram(program);
}

void GlRenderDevice::getProgramiv(unsigned int program, ProgramParameter pname,
                                  int &params) {
  glGetProgramiv(program, static_cast<GLenum>(pname), &params);
}

void GlRenderDevice::getProgramInfoLog(unsigned int program, size_t maxLength,
                                       char *infoLog) {
  glGetProgramInfoLog(program, static_cast<GLsizei>(maxLength), nullptr,
                      infoLog);
}

void GlRenderDevice::programUniform1f(unsigned int program, int location,
                                      float value) {
  glProgramUniform1f(program, location, value);
}

void GlRenderDevice::programUniform1i(unsigned int program, int location,
                                      int value) {
  glProgramUniform1i(program, location, value);
}

void GlRenderDevice::programUniform1ui(unsigned int program, int location,
                                       unsigned int value) {
  glProgramUniform1ui(program, location, value);
}

void GlRenderDevice::programUniform2f(unsigned int program, int location,
                                      float x, float y) {
  glProgramUniform2f(program, location, x, y);
}

void GlRenderDevice::programUniform3f(unsigned int program, int location,
                                      float x, float y, float z) {
  glProgramUniform3f(program, location, x, y, z);
}

void GlRenderDevice::programUniform4f(unsigned int program, int location,
                                      float x, float y, float z, float w) {
  glProgramUniform4f(program, location, x, y, z, w);
}

void GlRenderDevice::programUniform2i(unsigned int program, int location,
                                      int x, int y) {
  glProgramUniform2i(program, location, x, y);
}

void GlRenderDevice::programUniform3i(unsigned int program, int location,
                                      int x, int y, int z) {
  glProgramUniform3i(program, location, x, y, z);
}

void GlRenderDevice::programUniform4i(unsigned int program, int location,
                                      int x, int y, int z, int w) {
  glProgramUniform4i(program, location, x, y, z, w);
}

void GlRenderDevice::programUniform2ui(unsigned int program, int location,
                                       unsigned int x, unsigned int y) {
  glProgramUniform2ui(program, location, x, y);
}

void GlRenderDevice::programUniform3ui(unsigned int program, int location,
                                       unsigned int x, unsigned int y,
                                       unsigned int z) {
  glProgramUniform3ui(program, location, x, y, z);
}

void GlRenderDevice::programUniform4ui(unsigned int program, int location,
                                       unsigned int x, unsigned int y,
                                       unsigned int z, unsigned int w) {
  glProgramUniform4ui(program, location, x, y, z, w);
}

void GlRenderDevice::programUniformMatrix2fv(unsigned int program,
                                             int location, int count,
                                             bool transpose,
                                             const float *value) {
  glProgramUniformMatrix2fv(program, location, count,
                            transpose ? GL_TRUE : GL_FALSE, value);
}

void GlRenderDevice::programUniformMatrix3fv(unsigned int program,
                                             int location, int count,
                                             bool transpose,
                                             const float *value) {
  glProgramUniformMatrix3fv(program, location, count,
                            transpose ? GL_TRUE : GL_FALSE, value);
}

void GlRenderDevice::programUniformMatrix4fv(unsigned int program,
                                             int location, int count,
                                             bool transpose,
                                             const float *value) {
  glProgramUniformMatrix4fv(program, location, count,
                            transpose ? GL_TRUE : GL_FALSE, value);
}

void GlRenderDevice::genTextures(size_t n, unsigned int &textures) {
  glGenTextures(n, &textures);
}

void GlRenderDevice::bindTexture(TextureTarget target, unsigned int &texture) {
  glBindTexture(static_cast<GLenum>(target), texture);
}

void GlRenderDevice::setTextureParameter(TextureTarget target,
                                         TextureParameter pname,
                                         unsigned int param) {
  glTexParameteri(static_cast<GLenum>(target), static_cast<GLenum>(pname),
                  static_cast<GLint>(param));
}

void GlRenderDevice::setTextureParameter(TextureTarget target,
                                         TextureParameter pname,
                                         TextureWrapMode param) {
  glTexParameteri(static_cast<GLenum>(target), static_cast<GLenum>(pname),
                  static_cast<GLint>(param));
}

void GlRenderDevice::setTextureParameter(TextureTarget target,
                                         TextureParameter pname,
                                         MinFilterMode param) {
  glTexParameteri(static_cast<GLenum>(target), static_cast<GLenum>(pname),
                  static_cast<GLint>(param));
}

void GlRenderDevice::setTextureParameter(TextureTarget target,
                                         TextureParameter pname,
                                         MagFilterMode param) {
  glTexParameteri(static_cast<GLenum>(target), static_cast<GLenum>(pname),
                  static_cast<GLint>(param));
}

void GlRenderDevice::texImage2D(TextureTarget target, int level,
                                TextureInternalFormat internalFormat, int width,
                                int height, int border, PixelFormat format,
                                PixelType type, const void *data) {
  glTexImage2D(static_cast<GLenum>(target), level,
               static_cast<GLint>(internalFormat), width, height, border,
               static_cast<GLenum>(format), static_cast<GLenum>(type), data);
}

void GlRenderDevice::setActiveTexture(unsigned int slot) {
  glActiveTexture(GL_TEXTURE0 + slot);
}

void GlRenderDevice::deleteTextures(size_t n, unsigned int &textures) {
  glDeleteTextures(n, &textures);
}

void GlRenderDevice::generateMipmap(TextureTarget target) {
  glGenerateMipmap(static_cast<GLenum>(target));
}

void GlRenderDevice::useProgram(unsigned int program) { glUseProgram(program); }

void GlRenderDevice::drawArrays(PrimitiveType mode, int first, size_t count) {
  glDrawArrays(static_cast<GLenum>(mode), first, static_cast<GLsizei>(count));
}

void GlRenderDevice::drawElements(PrimitiveType mode, size_t count,
                                  IndexType type, const void *indices) {
  glDrawElements(static_cast<GLenum>(mode), static_cast<GLsizei>(count),
                 static_cast<GLenum>(type), indices);
}

void GlRenderDevice::invalidateState() {
  m_viewport = {0, 0, 0, 0};
  m_clearColor = {0, 0, 0, 0};
}

} // namespace lc::gpu
