add_library(learn_platform STATIC src/Window.cpp)
add_library(Learn::Platform ALIAS learn_platform)

target_include_directories(learn_platform PUBLIC include)
target_compile_definitions(learn_platform PUBLIC GLFW_INCLUDE_NONE)
target_link_libraries(learn_platform PUBLIC learn_glad glfw)
