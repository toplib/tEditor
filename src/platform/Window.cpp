#include "Window.h"
#include "platform/GlobalConfig.h"
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace lc::platform {

Window::Window(const WindowOptions &options) {
  spdlog::info("Creating new window \"{}\"", options.title);
  m_windowOptions = options;

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, LC_PLATFORM_GLFW_MAJOR_VERSION);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, LC_PLATFORM_GLFW_MINOR_VERSION);
  glfwWindowHint(GLFW_OPENGL_PROFILE, LC_PLATFORM_OPENGL_GLFW_PROFILE);

  glfwWindowHint(GLFW_VISIBLE, options.show ? GLFW_TRUE : GLFW_FALSE);
  m_handle = glfwCreateWindow(options.width, options.height,
                              options.title.c_str(), NULL, NULL);
  if (m_handle == NULL) {
    spdlog::error("Failed to create GLFW window!");
    throw std::runtime_error("Failed to create GLFW window!");
  }
  if (m_windowOptions.show) {
    glfwShowWindow(m_handle);
  } else {
    glfwHideWindow(m_handle);
  }
  glfwSetWindowUserPointer(m_handle, this);
}

void Window::framebufferSizeCallback(GLFWwindow *handle, int width,
                                     int height) {
  auto *window = static_cast<Window *>(glfwGetWindowUserPointer(handle));
  if (window && window->m_framebufferSizeCallback) {
    window->m_framebufferSizeCallback(width, height);
  }
}

Window::~Window() {
  if (m_handle) {
    glfwDestroyWindow(m_handle);
    spdlog::info("Window \"{}\" destroyed", m_windowOptions.title);
  }
}

void Window::setShouldClose(bool value) {
  glfwSetWindowShouldClose(m_handle, value);
}
void Window::pollEvents() { glfwPollEvents(); }
void Window::makeContextCurrent() { glfwMakeContextCurrent(m_handle); }
void Window::swapBuffers() { glfwSwapBuffers(m_handle); }
bool Window::shouldClose() const { return glfwWindowShouldClose(m_handle); }
GLFWwindow *Window::nativeHandle() const { return m_handle; }

void Window::setWindowOptions(WindowOptions &windowOptions) {
  m_windowOptions = windowOptions;
  glfwSetWindowSize(m_handle, m_windowOptions.width, m_windowOptions.height);
  glfwSetWindowTitle(m_handle, m_windowOptions.title.c_str());
  if (m_windowOptions.show) {
    glfwShowWindow(m_handle);
  } else {
    glfwHideWindow(m_handle);
  }
}
WindowOptions &Window::getWindowOptions() { return m_windowOptions; }

void Window::setTitle(const std::string &title) {
  m_windowOptions.title = title;
  glfwSetWindowTitle(m_handle, title.c_str());
}

void Window::setWindowSize(unsigned int width, unsigned int height) {
  m_windowOptions.width = width;
  m_windowOptions.height = height;

  glfwSetWindowSize(m_handle, width, height);
}

void Window::getFramebufferSize(int &width, int &height) const {
  glfwGetFramebufferSize(m_handle, &width, &height);
}

void Window::setShow(bool show) {
  m_windowOptions.show = show;

  if (show) {
    glfwShowWindow(m_handle);
  } else {
    glfwHideWindow(m_handle);
  }
}

} // namespace lc::platform
