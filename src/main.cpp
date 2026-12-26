#include "Constants.h"
#include "gpu/GLRenderDevice.h"
#include "graphics/Shader.h"
#include "graphics/ShaderProgram.h"
#include "graphics/ShaderSpecification.h"
#include "math/Transform.h"
#include "platform/GlContext.h"
#include "platform/GlfwContext.h"
#include "platform/Window.h"
#include "rendering/camera/Camera.h"
#include "rendering/camera/CameraViewProjection.h"
#include "rendering/mesh/Mesh.h"
#include "resource/ResourceHandle.h"
#include "resource/ResourceManager.h"
#include "resource/texture/Texture.h"
#include "ui/ImGuiContext.h"
#include <GLFW/glfw3.h>
#include <array>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <spdlog/spdlog.h>

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

int main() {
  spdlog::info("Starting tEditor ver. {}", LC_TEDITOR_VERSION_STRING);
  try {

    lc::platform::GlfwContext glfwContext;
    lc::platform::WindowOptions windowOptions{
        .title = "tEditor", .width = 800, .height = 600, .show = true};
    lc::platform::Window window(windowOptions);
    window.makeContextCurrent();
    lc::platform::GlContext glContext;
    lc::gpu::GlRenderDevice glDevice;
    int framebufferWidth = 0;
    int framebufferHeight = 0;
    window.getFramebufferSize(framebufferWidth, framebufferHeight);
    glDevice.setViewport({.x = 0,
                          .y = 0,
                          .width = framebufferWidth,
                          .height = framebufferHeight});
    window.setFramebufferSizeCallback(
        [glDevice = &glDevice, &framebufferWidth,
         &framebufferHeight](int width, int height) {
          framebufferWidth = width;
          framebufferHeight = height;
          glDevice->setViewport({.width = width, .height = height});
        });
    lc::resources::ResourceManger manager;

    lc::resources::TextureParameters parameters = {
        .path = "/home/toplib/V-Engine/res/texture.jpg",
        .width = 0,
        .height = 0,
        .channels = 3,
        .HDR = false,
        .textureWrapModeS = lc::gpu::TextureWrapMode::MirroredRepeat,
        .textureWrapModeT = lc::gpu::TextureWrapMode::MirroredRepeat,
        .minFilterMode = lc::gpu::MinFilterMode::LinearMipmapLinear,
        .magFilterMode = lc::gpu::MagFilterMode::Linear};

    lc::resources::ResourceHandle<lc::resources::Texture> textureHandle =
        manager.request<lc::resources::Texture>(
            "/home/toplib/V-Engine/res/texture.jpg", parameters);

    lc::resources::Texture *texture = manager.get(textureHandle);

    lc::rendering::Mesh quad;

    quad.setMesh({{{{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
                   {{0.5f, -0.5f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
                   {{0.5f, 0.5f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}},
                   {{-0.5f, 0.5f, 0.0f}, {0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}}},
                  {0, 1, 2, 2, 3, 0}});

    quad.build();

    lc::rendering::CameraState cameraState = {
        .transform =
            lc::math::Transform{
                .position = {0.0f, 0.0f, 5.0f},
                .rotation = {1.0f, 0.0f, 0.0f, 0.0f},
                .scale = {1.0f, 1.0f, 1.0f},
            },
        .projection{}};
    lc::rendering::Camera camera(cameraState);

    const glm::mat4 modelMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(2.0f));

    lc::graphics::Shader vertexShader(std::string(vertexShaderSource),
                                      lc::gpu::ShaderType::Vertex);
    lc::graphics::Shader fragmentShader(std::string(fragmentShaderSource),
                                        lc::gpu::ShaderType::Fragment);

    lc::graphics::ShaderProgram program;
    program.attach(vertexShader);
    program.attach(fragmentShader);
    program.link({{
                      .name = "m_texture",
                      .type = lc::graphics::InputType::Sampler2D,
                  },
                  {
                      .name = "uViewProjection",
                      .type = lc::graphics::InputType::Mat4,
                  },
                  {
                      .name = "uModel",
                      .type = lc::graphics::InputType::Mat4,
                  }});

    program.setField(
        {.name = "m_texture", .type = lc::graphics::InputType::Sampler2D}, 0u);

    lc::ui::ImGuiContext imGuiContext(window);
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGuiStyle &style = ImGui::GetStyle();
    ImGui::StyleColorsDark();

    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    while (!window.shouldClose()) {
      processInput(window.nativeHandle());

      glDevice.setClearColor({.r = 0.1f, .g = 0.1f, .b = 0.12f, .a = 1.0f});
      glDevice.clear(lc::gpu::ClearFlags::All);

      texture->bind();
      program.bind();
      quad.bind();
      program.setField(
          {.name = "uViewProjection", .type = lc::graphics::InputType::Mat4},
          lc::rendering::getViewProjection(
              camera.getState(), framebufferHeight > 0
                                     ? static_cast<float>(framebufferWidth) /
                                           static_cast<float>(framebufferHeight)
                                     : 1.0f));
      program.setField(
          {.name = "uModel", .type = lc::graphics::InputType::Mat4},
          modelMatrix);
      glDevice.drawElements(lc::gpu::PrimitiveType::Triangles, 6,
                            lc::gpu::IndexType::UnsignedInt, nullptr);
      texture->unbind();

      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplGlfw_NewFrame();
      ImGui::NewFrame();
      ImGui::ShowDemoWindow();

      if (ImGui::Begin("Window")) {
        ImGui::Text("Hello, world %d", 123);
        if (ImGui::Button("Save"))
          spdlog::info("Save");
        static std::array<char, 512> buf{};
        float f = 0;
        ImGui::InputText("string", buf.data(), buf.size());
        ImGui::SliderFloat("float", &f, 0.0f, 1.0f);
      }
      ImGui::End();

      ImGui::Render();
      quad.unbind();
      program.unbind();
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
      window.pollEvents();
      window.swapBuffers();
    }
  } catch (...) {
    spdlog::error("Failed to start tEditor!");
  }
  return 0;
}
