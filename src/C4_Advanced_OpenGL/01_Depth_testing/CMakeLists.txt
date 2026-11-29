learn_add_lesson(depth_testing
    TITLE "Depth testing"
    WIDTH 1600
    HEIGHT 900
    SOURCES Executor.cpp
    MODULES Rendering Model ImGui
    ASSETS model_loading
)
# Reuse the unpacked OBJ and textures from the model-loading lesson.
learn_stage_assets(depth_testing backpack "${PROJECT_SOURCE_DIR}/src/C3_Model_Loading/03_Model"
    resources/backpack.obj resources/backpack.mtl
    resources/ao.jpg resources/diffuse.jpg resources/normal.png
    resources/roughness.jpg resources/specular.jpg resources/source_attribution.txt
    resources/NotoSansSC-Medium.otf
)
