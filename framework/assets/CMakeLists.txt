add_library(learn_assets STATIC src/Assets.cpp)
add_library(Learn::Assets ALIAS learn_assets)

target_include_directories(learn_assets PUBLIC include)
target_compile_definitions(learn_assets PRIVATE NOMINMAX)
