#pragma once

#include <glad/glad.h>
#include <learn/platform/Input.h>

namespace learn {

struct Frame {
  double elapsedSeconds;
  float deltaSeconds;
  InputFrame input;
};

// Owns GLFW and one OpenGL context. Construct before any GPU resources.
class Window {
 public:
  Window(int width, int height, const char* title, int stencilBits = 0);
  ~Window();
  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  GLFWwindow* get() const { return window_; }
  float aspectRatio() const;

  template <typename Render>
  void run(Render render) {
    const double start = glfwGetTime();
    double previous = start;
    while (!glfwWindowShouldClose(window_)) {
      glfwPollEvents();
      if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window_, GLFW_TRUE);
      if (glfwWindowShouldClose(window_))
        break;
      const double now = glfwGetTime();
      const InputFrame input = pendingInput_;
      pendingInput_ = InputFrame{window_};
      render(Frame{now - start, static_cast<float>(now - previous), input});
      previous = now;
      glfwSwapBuffers(window_);
    }
  }

 private:
  GLFWwindow* window_ = nullptr;
  InputFrame pendingInput_{nullptr};
  double lastCursorX_ = 0.0;
  double lastCursorY_ = 0.0;
};

}  // namespace learn
