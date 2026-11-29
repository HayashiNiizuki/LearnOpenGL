add_library(learn_image_decode STATIC stb/stb_image.cpp)
add_library(Learn::ImageDecode ALIAS learn_image_decode)
target_include_directories(learn_image_decode SYSTEM PUBLIC stb)

add_library(learn_imgui_backend STATIC
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_glfw.cpp
    imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(learn_imgui_backend SYSTEM PUBLIC imgui)
target_link_libraries(learn_imgui_backend PRIVATE glfw ${CMAKE_DL_LIBS})
set_target_properties(learn_image_decode learn_imgui_backend PROPERTIES FOLDER "Dependencies")
