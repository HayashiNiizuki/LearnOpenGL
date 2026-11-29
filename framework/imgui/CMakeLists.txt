add_library(learn_imgui STATIC src/ImGuiLayer.cpp)
add_library(Learn::ImGui ALIAS learn_imgui)

target_include_directories(learn_imgui PUBLIC include)
target_link_libraries(learn_imgui
    PUBLIC learn_imgui_backend Learn::Platform
    PRIVATE Learn::Rendering
)
