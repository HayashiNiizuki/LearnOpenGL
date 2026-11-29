cmake_minimum_required(VERSION 3.22)
project(LearnOpenGL LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(cmake/Dependencies.cmake)
add_subdirectory(third_party)
add_subdirectory(framework)

include(cmake/AddLesson.cmake)
set(LEARNOPENGL_RUNTIME_DIR "${PROJECT_BINARY_DIR}/bin/$<CONFIG>")
add_subdirectory(src)
add_subdirectory(app)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT learnopengl)
