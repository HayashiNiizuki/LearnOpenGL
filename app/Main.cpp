#include "LessonRegistry.h"

#include <learn/assets/Assets.h>

#include <algorithm>
#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
  const auto& catalog = learn::lessonCatalog();
  if (argc == 1 || (argc == 2 && std::string_view(argv[1]) == "--list")) {
    std::cout << "Usage: learnopengl <lesson>\n\n";
    for (const auto& lesson : catalog)
      std::cout << "  " << lesson.id << "  " << lesson.title << '\n';
    return 0;
  }
  if (argc != 2) {
    std::cerr << "Expected one lesson ID. Run learnopengl --list to see the lessons.\n";
    return 2;
  }
  const std::string_view id = argv[1];
  const auto lesson = std::find_if(catalog.begin(), catalog.end(),
                                   [id](const auto& entry) { return entry.id == id; });
  if (lesson == catalog.end()) {
    std::cerr << "Unknown lesson: " << id << ". Run learnopengl --list.\n";
    return 2;
  }

  try {
    learn::Window window(lesson->width, lesson->height, lesson->title, lesson->stencilBits);
    if (!window.get())
      return 1;

    const learn::LessonContext context(window,
        learn::executableDirectory() / "assets" / std::string(lesson->id));
    lesson->execute(context);
  } catch (const std::exception& error) {
    std::cerr << id << ": " << error.what() << '\n';
    return 1;
  }
}
