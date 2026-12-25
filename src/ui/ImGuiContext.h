#pragma once
#include "platform/Window.h"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <spdlog/spdlog.h>

namespace lc::ui {

class ImGuiContext {
public:
  ImGuiContext(const platform::Window &window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui_ImplGlfw_InitForOpenGL(window.nativeHandle(), true);
    ImGui_ImplOpenGL3_Init();
    spdlog::info("ImGui initialized");
  }

  ~ImGuiContext() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    spdlog::info("ImGui terminated");
  }

  ImGuiContext(const ImGuiContext &) = delete;
  ImGuiContext &operator=(const ImGuiContext &) = delete;
  ImGuiContext(ImGuiContext &&) = delete;
  ImGuiContext &operator=(ImGuiContext &&) = delete;
};
} // namespace lc::ui
