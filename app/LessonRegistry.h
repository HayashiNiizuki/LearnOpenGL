#pragma once

#include <learn/lesson/Context.h>

#include <string_view>
#include <vector>

namespace learn {

struct Lesson {
  std::string_view id;
  const char* title;
  int width;
  int height;
  int stencilBits;
  Executor execute;
};

const std::vector<Lesson>& lessonCatalog();

}  // namespace learn
