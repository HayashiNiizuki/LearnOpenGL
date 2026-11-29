#pragma once

#include <learn/platform/Window.h>

#include <filesystem>
#include <utility>

namespace learn {

class LessonContext {
 public:
  LessonContext(Window& window, std::filesystem::path assetRoot)
      : window_(window), assetRoot_(std::move(assetRoot)) {}

  // The framework owns the GLFW user pointer and window input callbacks.
  GLFWwindow* window() const { return window_.get(); }
  float aspectRatio() const { return window_.aspectRatio(); }

  std::filesystem::path assetPath(const std::filesystem::path& relativePath) const {
    return assetRoot_ / relativePath;
  }

  // Calls draw once per frame, with the lesson's context current.
  template <typename Draw>
  void run(Draw draw) const {
    window_.run(std::move(draw));
  }

 private:
  Window& window_;
  std::filesystem::path assetRoot_;
};

using Executor = void (*)(const LessonContext&);

}  // namespace learn
