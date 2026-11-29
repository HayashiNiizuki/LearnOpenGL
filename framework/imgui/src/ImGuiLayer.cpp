#include <learn/imgui/ImGuiLayer.h>

#include <learn/rendering/Camera.h>

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <cstdio>
#include <stdexcept>

namespace learn {

namespace {

void drawVector(const char* label, const glm::vec3& values) {
  ImGui::PushID(label);
  ImGui::TextUnformatted(label);
  const char* axes[] = {"x", "y", "z"};
  for (int axis = 0; axis < 3; ++axis) {
    if (axis > 0)
      ImGui::SameLine();
    ImGui::TextUnformatted(axes[axis]);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(80.0f);
    ImGui::PushID(axis);
    char text[32];
    std::snprintf(text, sizeof(text), "%.4f", values[axis]);
    ImGui::InputText("##value", text, sizeof(text), ImGuiInputTextFlags_ReadOnly);
    ImGui::PopID();
  }
  ImGui::PopID();
}

}  // namespace

ImGuiLayer::ImGuiLayer(GLFWwindow* window, const std::filesystem::path& iniFile,
                       const std::filesystem::path& font,
                       float fontSize)
    : iniPath_(iniFile.string()) {
  const auto fontPath = font.string();
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  auto& io = ImGui::GetIO();
  io.IniFilename = iniPath_.c_str();
  if (!fontPath.empty()) {
    io.FontDefault = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), fontSize);
  }
  ImGui::StyleColorsDark();

  // The backend chains the existing window input callbacks.
  if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
    ImGui::DestroyContext();
    throw std::runtime_error("Cannot initialize the ImGui GLFW backend");
  }
  if (!ImGui_ImplOpenGL3_Init("#version 330")) {
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    throw std::runtime_error("Cannot initialize the ImGui OpenGL backend");
  }
}

ImGuiLayer::~ImGuiLayer() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}

void ImGuiLayer::beginFrame() const {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
}

InputCapture ImGuiLayer::inputCapture() const {
  const auto& io = ImGui::GetIO();
  return {io.WantCaptureKeyboard, io.WantCaptureMouse};
}

void ImGuiLayer::drawCameraPanel(const Camera& camera) const {
  if (ImGui::Begin("CAMERA")) {
    drawVector("Camera Location", camera.Position);
    drawVector("Camera Viewport", camera.Front);
  }
  ImGui::End();
}

void ImGuiLayer::render() const {
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

}  // namespace learn
