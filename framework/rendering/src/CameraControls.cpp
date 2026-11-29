#include <learn/rendering/CameraControls.h>

#include <learn/platform/Window.h>

namespace learn {

namespace {

struct KeyBinding {
  int key;
  Camera_Movement direction;
  bool vertical = false;
};

constexpr KeyBinding movementKeys[] = {
    {GLFW_KEY_W, FORWARD}, {GLFW_KEY_S, BACKWARD},
    {GLFW_KEY_A, LEFT}, {GLFW_KEY_D, RIGHT},
    {GLFW_KEY_E, UP, true}, {GLFW_KEY_C, DOWN, true},
};

}  // namespace

void CameraControls::update(const Frame& frame, InputCapture capture) const {
  const auto& input = frame.input;
  if (!capture.mouse) {
    if (input.leftDragX != 0.0 || input.leftDragY != 0.0) {
      camera_.ProcessMouseMovement(static_cast<float>(input.leftDragX),
                                   static_cast<float>(input.leftDragY));
    }
    if (scrollMovement_ && input.scrollSteps != 0) {
      const int direction = input.scrollSteps > 0 ? 1 : -1;
      for (int steps = input.scrollSteps; steps != 0; steps -= direction)
        camera_.ProcessMouseScroll(static_cast<float>(direction));
    }
  }

  if (!capture.keyboard) {
    const bool fly = movement_ == Movement::Fly;
    for (const auto& binding : movementKeys) {
      if ((!fly && binding.vertical) || !input.keyDown(binding.key))
        continue;
      camera_.ProcessKeyboard(binding.direction, frame.deltaSeconds);
      if (fly)
        break;
    }
  }
}

}  // namespace learn
