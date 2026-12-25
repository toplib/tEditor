#pragma once

namespace lc::rendering {

class Material {
  Material();
  virtual ~Material();

  virtual void bind();
  virtual void unbind();
};

} // namespace lc::rendering
