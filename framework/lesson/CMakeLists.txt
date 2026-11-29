add_library(learn_lesson INTERFACE)
add_library(Learn::Lesson ALIAS learn_lesson)

target_include_directories(learn_lesson INTERFACE include)
target_link_libraries(learn_lesson INTERFACE Learn::Platform)
