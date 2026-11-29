#pragma once

#include <GLFW/glfw3.h>

namespace learn {

struct InputFrame {
  GLFWwindow* window;
  double leftDragX = 0.0;
  double leftDragY = 0.0;
  int scrollSteps = 0;

  bool keyDown(int key) const { return glfwGetKey(window, key) == GLFW_PRESS; }
};

struct InputCapture {
  bool keyboard = false;
  bool mouse = false;
};

}  // namespace learn
