#include "Constants.h"
#include "gpu/GLRenderDevice.h"
#include "graphics/Shader.h"
#include "graphics/ShaderProgram.h"
#include "graphics/ShaderSpecification.h"
#include "platform/GlContext.h"
#include "platform/GlfwContext.h"
#include "platform/Window.h"
#include "rendering/mesh/Mesh.h"
#include "rendering/texturing/Texture.h"
#include "resource/ResourceHandle.h"
#include "resource/ResourceManager.h"
#include "ui/ImGuiContext.h"
#include "utils/FileSystemUtils.h"
#include <AL/al.h>
#include <GLFW/glfw3.h>
#include <filesystem>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <spdlog/spdlog.h>
#include <stb_image.h>
#include <stdexcept>

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  auto *glDevice =
      static_cast<lc::gpu::GlRenderDevice *>(glfwGetWindowUserPointer(window));
  if (glDevice)
    glDevice->setViewport({.x = 0, .y = 0, .width = width, .height = height});
}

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
    glDevice.setViewport({.x = 0, .y = 0, .width = 800, .height = 600});
    glfwSetWindowUserPointer(window.nativeHandle(), &glDevice);
    glfwSetFramebufferSizeCallback(
        window.nativeHandle(),
        framebuffer_size_callback); // TODO: Move to the window class

    try {

      std::string vertexShaderSource = lc::utils::readFile(
          std::filesystem::current_path() / "res" / "vs.glsl");
      std::string fragmentShaderSource = lc::utils::readFile(
          std::filesystem::current_path() / "res" / "vs.glsl");
    } catch (const std::runtime_error &error) {
      spdlog::error("Failed to load vs_source and fs_source: {}. But it's okay "
                    "because they're useless for now",
                    error.what());
    }
    lc::resources::ResourceManger manager;

    lc::rendering::TextureParameters parameters = {
        .path = "/home/toplib/V-Engine/res/texture.jpg",
        .width = 0,
        .height = 0,
        .channels = 3,
        .HDR = false,
        .textureWrapModeS = lc::gpu::TextureWrapMode::MirroredRepeat,
        .textureWrapModeT = lc::gpu::TextureWrapMode::MirroredRepeat,
        .minFilterMode = lc::gpu::MinFilterMode::LinearMipmapLinear,
        .magFilterMode = lc::gpu::MagFilterMode::Linear};

    lc::resources::ResourceHandle<lc::rendering::Texture> textureHandle =
        manager.request<lc::rendering::Texture>(
            "/home/toplib/V-Engine/res/texture.jpg", parameters);

    lc::rendering::Texture *texture = manager.get(textureHandle);

    lc::rendering::Mesh quad;

    quad.setMesh({{{{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
                   {{0.5f, -0.5f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
                   {{0.5f, 0.5f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}},
                   {{-0.5f, 0.5f, 0.0f}, {0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}}},
                  {0, 1, 2, 2, 3, 0}});

    quad.build();
    lc::graphics::Shader vertexShader(vertexShaderSource,
                                      lc::gpu::ShaderType::Vertex);
    lc::graphics::Shader fragmentShader(fragmentShaderSource,
                                        lc::gpu::ShaderType::Fragment);

    lc::graphics::ShaderProgram program;
    program.attach(vertexShader);
    program.attach(fragmentShader);
    program.link({{
        .name = "m_texture",
        .type = lc::graphics::InputType::Sampler2D,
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
        static char buf[512] = "";
        float f = 0;
        ImGui::InputText("string", buf, IM_COUNTOF(buf));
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
