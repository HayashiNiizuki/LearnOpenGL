#pragma once

#include <learn/platform/Input.h>

#include <filesystem>
#include <string>

struct GLFWwindow;

namespace learn {

class Camera;

class ImGuiLayer {
 public:
  ImGuiLayer(GLFWwindow* window, const std::filesystem::path& iniFile,
                      const std::filesystem::path& font = {},
                      float fontSize = 16.0f);
  ~ImGuiLayer();
  ImGuiLayer(const ImGuiLayer&) = delete;
  ImGuiLayer& operator=(const ImGuiLayer&) = delete;

  void beginFrame() const;
  InputCapture inputCapture() const;
  void drawCameraPanel(const Camera& camera) const;
  void render() const;

 private:
  std::string iniPath_;
};

}  // namespace learn
