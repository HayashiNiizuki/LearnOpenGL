#include <learn/lesson/Context.h>

namespace learn::lessons::window {

void execute(const LessonContext& context) {
  context.run([](const Frame&) {
    glClearColor(0.4666666667f, 0.2f, 0.5529411765f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
  });
}

}  // namespace learn::lessons::window
