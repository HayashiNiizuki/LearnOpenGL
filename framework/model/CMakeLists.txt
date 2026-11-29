add_library(learn_model STATIC src/Mesh.cpp src/Model.cpp)
add_library(Learn::Model ALIAS learn_model)

target_include_directories(learn_model PUBLIC include)
target_link_libraries(learn_model PUBLIC Learn::Rendering assimp::assimp)
