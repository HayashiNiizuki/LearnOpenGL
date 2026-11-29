add_library(learn_rendering STATIC src/Camera.cpp src/CameraControls.cpp src/Shader.cpp src/Texture.cpp)
add_library(Learn::Rendering ALIAS learn_rendering)

target_include_directories(learn_rendering PUBLIC include)
target_link_libraries(learn_rendering PUBLIC Learn::Platform learn_glm PRIVATE Learn::ImageDecode)
