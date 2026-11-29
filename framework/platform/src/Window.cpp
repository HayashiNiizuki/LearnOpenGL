#include <learn/platform/Window.h>

#include <cstdio>

namespace learn {

Window::Window(int width, int height, const char* title, int stencilBits) {
  glfwSetErrorCallback([](int code, const char* message) {
    std::fprintf(stderr, "GLFW (%d): %s\n", code, message);
  });
  if (!glfwInit())
    return;

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_STENCIL_BITS, stencilBits);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
  window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
  if (!window_) {
    glfwTerminate();
    return;
  }

  glfwMakeContextCurrent(window_);
  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    std::fprintf(stderr, "Failed to initialize GLAD\n");
    glfwDestroyWindow(window_);
    window_ = nullptr;
    glfwTerminate();
    return;
  }

  pendingInput_.window = window_;
  glfwGetCursorPos(window_, &lastCursorX_, &lastCursorY_);
  glfwSetWindowUserPointer(window_, this);
  glfwSetCursorPosCallback(window_, [](GLFWwindow* handle, double x, double y) {
    auto& window = *static_cast<Window*>(glfwGetWindowUserPointer(handle));
    if (glfwGetMouseButton(handle, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
      window.pendingInput_.leftDragX += x - window.lastCursorX_;
      window.pendingInput_.leftDragY += window.lastCursorY_ - y;
    }
    window.lastCursorX_ = x;
    window.lastCursorY_ = y;
  });
  glfwSetScrollCallback(window_, [](GLFWwindow* handle, double, double y) {
    auto& window = *static_cast<Window*>(glfwGetWindowUserPointer(handle));
    window.pendingInput_.scrollSteps += (y > 0.0) - (y < 0.0);
  });

  glfwGetFramebufferSize(window_, &width, &height);
  glViewport(0, 0, width, height);
  glfwSetFramebufferSizeCallback(window_, [](GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
  });
}

Window::~Window() {
  if (window_) {
    glfwDestroyWindow(window_);
    glfwTerminate();
  }
}

float Window::aspectRatio() const {
  int width, height;
  glfwGetFramebufferSize(window_, &width, &height);
  if (width == 0 || height == 0)
    return 1.0f;
  return static_cast<float>(width) / static_cast<float>(height);
}

}  // namespace learn
