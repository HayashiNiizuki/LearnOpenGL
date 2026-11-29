#pragma once

#include <learn/platform/Input.h>
#include <learn/rendering/Camera.h>

namespace learn {

struct Frame;

class CameraControls {
 public:
  enum class Movement { Fly, Wasd };

  explicit CameraControls(Camera& camera, Movement movement = Movement::Fly,
                          bool scrollMovement = true)
      : camera_(camera), movement_(movement), scrollMovement_(scrollMovement) {}

  void update(const Frame& frame, InputCapture capture = {}) const;

 private:
  Camera& camera_;
  Movement movement_;
  bool scrollMovement_;
};

}  // namespace learn
