add_subdirectory(platform)
add_subdirectory(assets)
add_subdirectory(rendering)
add_subdirectory(model)
add_subdirectory(imgui)
add_subdirectory(lesson)

set_target_properties(
    learn_platform learn_assets learn_rendering learn_model learn_imgui
    PROPERTIES FOLDER "Framework"
)
