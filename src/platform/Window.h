#pragma once

#include <GLFW/glfw3.h>
#include <functional>
#include <string>
#include <utility>

namespace lc::platform {

struct WindowOptions {
  std::string title = "No title provided. (Default)";
  unsigned int width = 800;
  unsigned int height = 600;
  bool show = true;
};

class Window {
public:
  explicit Window(const WindowOptions &options);
  ~Window();

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;
  Window(Window &&) = delete;
  Window &operator=(Window &&) = delete;

  void pollEvents();
  void swapBuffers();
  bool shouldClose() const;
  void setShouldClose(bool value);
  void makeContextCurrent();

  WindowOptions &getWindowOptions();
  void setWindowOptions(WindowOptions &windowOptions);
  GLFWwindow *nativeHandle() const;

  void setTitle(const std::string &title);
  void setWindowSize(unsigned int width, unsigned int height);
  void getFramebufferSize(int &width, int &height) const;
  void setShow(bool show);

  template <typename F> void setFramebufferSizeCallback(F &&callback) {
    m_framebufferSizeCallback = std::forward<F>(callback);
    glfwSetFramebufferSizeCallback(m_handle, &Window::framebufferSizeCallback);
  }

private:
  static void framebufferSizeCallback(GLFWwindow *handle, int width,
                                      int height);

  WindowOptions m_windowOptions;
  GLFWwindow *m_handle;
  std::function<void(int, int)> m_framebufferSizeCallback;
};

} // namespace lc::platform
