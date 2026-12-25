#pragma once

#include <cstddef>
#include <glad/gl.h>
#include <stdint.h>
#include <string>

namespace lc::gpu {

enum class ClearFlags : uint32_t {
  None = 0,
  Color = GL_COLOR_BUFFER_BIT,
  Depth = GL_DEPTH_BUFFER_BIT,
  Stencil = GL_STENCIL_BUFFER_BIT,
  All = Color | Depth | Stencil,
};

enum class BufferTarget : uint32_t {
  Array = GL_ARRAY_BUFFER,
  AtomicCounter = GL_ATOMIC_COUNTER_BUFFER,
  CopyRead = GL_COPY_READ_BUFFER,
  CopyWrite = GL_COPY_WRITE_BUFFER,
  DispatchIndirect = GL_DISPATCH_INDIRECT_BUFFER,
  DrawIndirect = GL_DRAW_INDIRECT_BUFFER,
  ElementArray = GL_ELEMENT_ARRAY_BUFFER,
  PixelPack = GL_PIXEL_PACK_BUFFER,
  PixelUnpack = GL_PIXEL_UNPACK_BUFFER,
  Query = GL_QUERY_BUFFER,
  ShaderStorage = GL_SHADER_STORAGE_BUFFER,
  Texture = GL_TEXTURE_BUFFER,
  TransformFeedback = GL_TRANSFORM_FEEDBACK_BUFFER,
  Uniform = GL_UNIFORM_BUFFER,
};

enum class BufferUsage : uint32_t {
  StreamDraw = GL_STREAM_DRAW,
  StreamRead = GL_STREAM_READ,
  StreamCopy = GL_STREAM_COPY,
  StaticDraw = GL_STATIC_DRAW,
  StaticRead = GL_STATIC_READ,
  StaticCopy = GL_STATIC_COPY,
  DynamicDraw = GL_DYNAMIC_DRAW,
  DynamicRead = GL_DYNAMIC_READ,
  DynamicCopy = GL_DYNAMIC_COPY,
};

enum class VertexAttribType : uint32_t {
  Byte = GL_BYTE,
  UnsignedByte = GL_UNSIGNED_BYTE,
  Short = GL_SHORT,
  UnsignedShort = GL_UNSIGNED_SHORT,
  Int = GL_INT,
  UnsignedInt = GL_UNSIGNED_INT,
  HalfFloat = GL_HALF_FLOAT,
  Float = GL_FLOAT,
  Double = GL_DOUBLE,
  Fixed = GL_FIXED,
};

enum class ProgramParameter : uint32_t {
  DeleteStatus = GL_DELETE_STATUS,
  LinkStatus = GL_LINK_STATUS,
  ValidateStatus = GL_VALIDATE_STATUS,
  InfoLogLength = GL_INFO_LOG_LENGTH,
  AttachedShaders = GL_ATTACHED_SHADERS,
  ActiveAtomicCounterBuffers = GL_ACTIVE_ATOMIC_COUNTER_BUFFERS,
  ActiveAttributes = GL_ACTIVE_ATTRIBUTES,
  ActiveAttributeMaxLength = GL_ACTIVE_ATTRIBUTE_MAX_LENGTH,
  ActiveUniforms = GL_ACTIVE_UNIFORMS,
  ActiveUniformBlocks = GL_ACTIVE_UNIFORM_BLOCKS,
  ActiveUniformBlockMaxNameLength = GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH,
  ActiveUniformMaxLength = GL_ACTIVE_UNIFORM_MAX_LENGTH,
  TransformFeedbackBufferMode = GL_TRANSFORM_FEEDBACK_BUFFER_MODE,
  TransformFeedbackVaryings = GL_TRANSFORM_FEEDBACK_VARYINGS,
  TransformFeedbackVaryingMaxLength = GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH,
  GeometryVerticesOut = GL_GEOMETRY_VERTICES_OUT,
  GeometryInputType = GL_GEOMETRY_INPUT_TYPE,
  GeometryOutputType = GL_GEOMETRY_OUTPUT_TYPE,
};

enum class ShaderParameter : uint32_t {
  ShaderType = GL_SHADER_TYPE,
  DeleteStatus = GL_DELETE_STATUS,
  CompileStatus = GL_COMPILE_STATUS,
  InfoLogLength = GL_INFO_LOG_LENGTH,
  SourceLength = GL_SHADER_SOURCE_LENGTH,
};

enum class PrimitiveType : uint32_t {
  Points = GL_POINTS,
  Lines = GL_LINES,
  LineLoop = GL_LINE_LOOP,
  LineStrip = GL_LINE_STRIP,
  Triangles = GL_TRIANGLES,
  TriangleStrip = GL_TRIANGLE_STRIP,
  TriangleFan = GL_TRIANGLE_FAN,
};

enum class IndexType : uint32_t {
  UnsignedByte = GL_UNSIGNED_BYTE,
  UnsignedShort = GL_UNSIGNED_SHORT,
  UnsignedInt = GL_UNSIGNED_INT,
};

enum class TextureWrapMode : uint32_t {
  Repeat = GL_REPEAT,
  MirroredRepeat = GL_MIRRORED_REPEAT,
  ClampToEdge = GL_CLAMP_TO_EDGE,
};

enum class MinFilterMode : uint32_t {
  Nearest = GL_NEAREST,
  Linear = GL_LINEAR,
  NearestMipmapNearest = GL_NEAREST_MIPMAP_NEAREST,
  LinearMipmapNearest = GL_LINEAR_MIPMAP_NEAREST,
  NearestMipmapLinear = GL_NEAREST_MIPMAP_LINEAR,
  LinearMipmapLinear = GL_LINEAR_MIPMAP_LINEAR,
};

enum class MagFilterMode : uint32_t {
  Nearest = GL_NEAREST,
  Linear = GL_LINEAR,
};

enum class TextureTarget : uint32_t {
  Texture1D = GL_TEXTURE_1D,
  Texture2D = GL_TEXTURE_2D,
  Texture3D = GL_TEXTURE_3D,
  Texture1DArray = GL_TEXTURE_1D_ARRAY,
  Texture2DArray = GL_TEXTURE_2D_ARRAY,
  TextureCubeMap = GL_TEXTURE_CUBE_MAP,
  TextureCubeMapPositiveX = GL_TEXTURE_CUBE_MAP_POSITIVE_X,
  TextureCubeMapNegativeX = GL_TEXTURE_CUBE_MAP_NEGATIVE_X,
  TextureCubeMapPositiveY = GL_TEXTURE_CUBE_MAP_POSITIVE_Y,
  TextureCubeMapNegativeY = GL_TEXTURE_CUBE_MAP_NEGATIVE_Y,
  TextureCubeMapPositiveZ = GL_TEXTURE_CUBE_MAP_POSITIVE_Z,
  TextureCubeMapNegativeZ = GL_TEXTURE_CUBE_MAP_NEGATIVE_Z,
  Texture2DMultisample = GL_TEXTURE_2D_MULTISAMPLE,
  TextureRectangle = GL_TEXTURE_RECTANGLE,
};

enum class TextureParameter : uint32_t {
  WrapS = GL_TEXTURE_WRAP_S,
  WrapT = GL_TEXTURE_WRAP_T,
  WrapR = GL_TEXTURE_WRAP_R,
  MinFilter = GL_TEXTURE_MIN_FILTER,
  MagFilter = GL_TEXTURE_MAG_FILTER,
};

enum class TextureInternalFormat : uint32_t {
  RGB = GL_RGB,
  RGBA = GL_RGBA,
  Red = GL_RED,
  RG = GL_RG,
  R8 = GL_R8,
  RG8 = GL_RG8,
  RGB8 = GL_RGB8,
  RGBA8 = GL_RGBA8,
  R16 = GL_R16,
  RG16 = GL_RG16,
  RGB16 = GL_RGB16,
  RGBA16 = GL_RGBA16,
  R8SNorm = GL_R8_SNORM,
  RG8SNorm = GL_RG8_SNORM,
  RGB8SNorm = GL_RGB8_SNORM,
  RGBA8SNorm = GL_RGBA8_SNORM,
  R16SNorm = GL_R16_SNORM,
  RG16SNorm = GL_RG16_SNORM,
  RGB16SNorm = GL_RGB16_SNORM,
  RGBA16SNorm = GL_RGBA16_SNORM,
  R8UI = GL_R8UI,
  RG8UI = GL_RG8UI,
  RGB8UI = GL_RGB8UI,
  RGBA8UI = GL_RGBA8UI,
  R16UI = GL_R16UI,
  RG16UI = GL_RG16UI,
  RGB16UI = GL_RGB16UI,
  RGBA16UI = GL_RGBA16UI,
  R32UI = GL_R32UI,
  RG32UI = GL_RG32UI,
  RGB32UI = GL_RGB32UI,
  RGBA32UI = GL_RGBA32UI,
  R8I = GL_R8I,
  RG8I = GL_RG8I,
  RGB8I = GL_RGB8I,
  RGBA8I = GL_RGBA8I,
  R16I = GL_R16I,
  RG16I = GL_RG16I,
  RGB16I = GL_RGB16I,
  RGBA16I = GL_RGBA16I,
  R32I = GL_R32I,
  RG32I = GL_RG32I,
  RGB32I = GL_RGB32I,
  RGBA32I = GL_RGBA32I,
  R16F = GL_R16F,
  RG16F = GL_RG16F,
  RGB16F = GL_RGB16F,
  RGBA16F = GL_RGBA16F,
  R32F = GL_R32F,
  RG32F = GL_RG32F,
  RGB32F = GL_RGB32F,
  RGBA32F = GL_RGBA32F,
  CompressedRGBAS3TCDXT1 = GL_COMPRESSED_RGBA_S3TC_DXT1_EXT,
  CompressedRGBS3TCDXT1 = GL_COMPRESSED_RGB_S3TC_DXT1_EXT,
  CompressedRGBAS3TCDXT3 = GL_COMPRESSED_RGBA_S3TC_DXT3_EXT,
  CompressedRGBAS3TCDXT5 = GL_COMPRESSED_RGBA_S3TC_DXT5_EXT,
  CompressedRedRGTC1 = GL_COMPRESSED_RED_RGTC1,
  CompressedSignedRedRGTC1 = GL_COMPRESSED_SIGNED_RED_RGTC1,
  CompressedRGRGTC2 = GL_COMPRESSED_RG_RGTC2,
  CompressedSignedRGRGTC2 = GL_COMPRESSED_SIGNED_RG_RGTC2,
  DepthComponent = GL_DEPTH_COMPONENT,
  DepthComponent16 = GL_DEPTH_COMPONENT16,
  DepthComponent24 = GL_DEPTH_COMPONENT24,
  DepthComponent32 = GL_DEPTH_COMPONENT32,
  DepthComponent32F = GL_DEPTH_COMPONENT32F,
  Depth24Stencil8 = GL_DEPTH24_STENCIL8,
  Depth32FStencil8 = GL_DEPTH32F_STENCIL8,
  StencilIndex8 = GL_STENCIL_INDEX8,
  StencilIndex16 = GL_STENCIL_INDEX16,
  SRGB8 = GL_SRGB8,
  SRGB8Alpha8 = GL_SRGB8_ALPHA8,
};

enum class PixelFormat : uint32_t {
  Red = GL_RED,
  RG = GL_RG,
  RGB = GL_RGB,
  BGR = GL_BGR,
  RGBA = GL_RGBA,
  BGRA = GL_BGRA,
  Alpha = GL_ALPHA,
  DepthComponent = GL_DEPTH_COMPONENT,
  StencilIndex = GL_STENCIL_INDEX,
  DepthStencil = GL_DEPTH_STENCIL,
};

enum class PixelType : uint32_t {
  UnsignedByte = GL_UNSIGNED_BYTE,
  Byte = GL_BYTE,
  UnsignedShort = GL_UNSIGNED_SHORT,
  Short = GL_SHORT,
  UnsignedInt = GL_UNSIGNED_INT,
  Int = GL_INT,
  Float = GL_FLOAT,
  HalfFloat = GL_HALF_FLOAT,
};

enum class ShaderType : uint32_t {
  Vertex = GL_VERTEX_SHADER,
  Fragment = GL_FRAGMENT_SHADER,
};

inline std::string toString(ShaderType type) {
  switch (type) {
  case ShaderType::Vertex:
    return "ShaderType::Vertex";
  case ShaderType::Fragment:
    return "ShaderType::Fragment";
  default:
    return "Unknown";
  }
}

struct Viewport {
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;

  bool operator==(const Viewport &other) const {
    return x == other.x && y == other.y && width == other.width &&
           height == other.height;
  }
};

struct Color {
  float r;
  float g;
  float b;
  float a = 1.0f;

  bool operator==(const Color &other) const {
    return r == other.r && g == other.g && b == other.b && a == other.a;
  }
};

class GlRenderDevice {
public:
  explicit GlRenderDevice();
  ~GlRenderDevice();

  void setViewport(const Viewport &viewport);
  void setClearColor(const Color &color);
  void clear(ClearFlags flags);

  void genVertexArrays(size_t n, unsigned int &vao);
  void bindVertexArray(unsigned int &vao);
  void genBuffers(size_t n, unsigned int &buf);
  void bindBuffer(BufferTarget target, unsigned int buffer);
  void bufferData(BufferTarget target, size_t size, const void *data,
                  BufferUsage usage);
  void deleteBuffers(size_t n, unsigned int &buf);
  void deleteVertexArrays(size_t n, unsigned int &buf);
  void vertexAttribPointer(unsigned int index, int size, VertexAttribType type,
                           bool normalized, size_t stride, const void *pointer);
  void enableVertexAttribArray(unsigned int index);

  unsigned int createShader(const ShaderType &type);
  void deleteShader(unsigned int shader);
  void compileShader(unsigned int shader);
  void shaderSource(unsigned int shader, size_t count,
                    const std::string &source, size_t length);
  void getShaderiv(unsigned int shader, ShaderParameter pname, int &params);
  void getShaderInfoLog(unsigned int shader, size_t maxLength, char *infoLog);

  unsigned int createProgram();
  void deleteProgram(unsigned int id);
  void attachShader(unsigned int program, unsigned int shader);
  void linkProgram(unsigned int program);
  void getProgramiv(unsigned int program, ProgramParameter pname, int &params);
  void getProgramInfoLog(unsigned int program, size_t maxLength, char *infoLog);

  void programUniform1f(unsigned int program, int location, float value);
  void programUniform1i(unsigned int program, int location, int value);
  void programUniform1ui(unsigned int program, int location,
                         unsigned int value);
  void programUniform2f(unsigned int program, int location, float x, float y);
  void programUniform3f(unsigned int program, int location, float x, float y,
                        float z);
  void programUniform4f(unsigned int program, int location, float x, float y,
                        float z, float w);
  void programUniform2i(unsigned int program, int location, int x, int y);
  void programUniform3i(unsigned int program, int location, int x, int y,
                        int z);
  void programUniform4i(unsigned int program, int location, int x, int y,
                        int z, int w);
  void programUniform2ui(unsigned int program, int location, unsigned int x,
                         unsigned int y);
  void programUniform3ui(unsigned int program, int location, unsigned int x,
                         unsigned int y, unsigned int z);
  void programUniform4ui(unsigned int program, int location, unsigned int x,
                         unsigned int y, unsigned int z, unsigned int w);
  void programUniformMatrix2fv(unsigned int program, int location, int count,
                               bool transpose, const float *value);
  void programUniformMatrix3fv(unsigned int program, int location, int count,
                               bool transpose, const float *value);
  void programUniformMatrix4fv(unsigned int program, int location, int count,
                               bool transpose, const float *value);

  void genTextures(size_t n, unsigned int &textures);
  void bindTexture(TextureTarget target, unsigned int &texture);
  void setTextureParameter(TextureTarget target, TextureParameter pname,
                           unsigned int param);
  void setTextureParameter(TextureTarget target, TextureParameter pname,
                           TextureWrapMode param);
  void setTextureParameter(TextureTarget target, TextureParameter pname,
                           MinFilterMode param);
  void setTextureParameter(TextureTarget target, TextureParameter pname,
                           MagFilterMode param);

  void texImage2D(TextureTarget target, int level,
                  TextureInternalFormat internalFormat, int width, int height,
                  int border, PixelFormat format, PixelType type,
                  const void *data);
  void setActiveTexture(unsigned int slot);

  void deleteTextures(size_t n, unsigned int &textures);
  void generateMipmap(TextureTarget target);

  void useProgram(unsigned int program);
  void drawArrays(PrimitiveType mode, int first, size_t count);
  void drawElements(PrimitiveType mode, size_t count, IndexType type,
                    const void *indices);
  void invalidateState();

private:
  Viewport m_viewport;
  Color m_clearColor;
};
} // namespace lc::gpu
