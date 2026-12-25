#pragma once

#include <GLFW/glfw3.h>
#include <string>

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

  void setTitle(std::string title);
  void setWindowSize(unsigned int width, unsigned int height);
  void setShow(bool show);

  static void framebufferSizeCallback(GLFWwindow *window, int width,
                                      int height);

private:
  WindowOptions m_windowOptions;
  GLFWwindow *m_handle;
};

} // namespace lc::platform
