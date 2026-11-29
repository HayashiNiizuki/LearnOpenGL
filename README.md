# LearnOpenGL 学习工程

从仓库根目录配置 CMake。统一的 `learnopengl` 程序通过命令行选择要运行的章节执行器。运行实验需要支持 OpenGL 3.3 Core 的驱动和桌面会话。[LearnOpenGL 原教程](https://learnopengl.com/)

## Windows · Visual Studio 2022

需要 Visual Studio 2022 的「使用 C++ 的桌面开发」工作负载，包含 MSVC v143 x64/x86 和 Windows 10 或 11 SDK。命令行需要 CMake 3.22 或更高版本。直接在 VS 中打开仓库文件夹时，使用 Visual Studio Installer 中的「适用于 Windows 的 C++ CMake 工具」。

```powershell
cmake -S . -B build/vs2022 -G "Visual Studio 17 2022" -A x64
cmake --build build/vs2022 --config Debug --target learnopengl --parallel
.\build\vs2022\bin\Debug\learnopengl.exe --list
.\build\vs2022\bin\Debug\learnopengl.exe depth_testing
```

也可以打开生成的 `build/vs2022/LearnOpenGL.sln`。启动项目为 `learnopengl`，初始调试参数为 `window`。要调试其他实验，在项目的「调试 → 命令参数」里填入实验 ID，再按 F5。

## Ubuntu

需要 CMake 3.22 或更高版本，以及支持 C++17 的编译器。Ubuntu 20.04 自带的 CMake 3.16 需要升级，或使用新版 CMake 的便携版。

```bash
sudo apt install build-essential libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
cmake -S . -B build/ubuntu -DCMAKE_BUILD_TYPE=Debug
cmake --build build/ubuntu --target learnopengl --parallel
./build/ubuntu/bin/Debug/learnopengl --list
./build/ubuntu/bin/Debug/learnopengl depth_testing
```

GLFW、GLAD、GLM、stb_image 和 ImGui 来自仓库。Ubuntu 可通过 `sudo apt install libassimp-dev` 使用系统的 Assimp。Windows 和没有 Assimp CMake 包的 Linux 默认下载并验证固定的 Assimp 5.4.3，构建 OBJ 和 glTF 导入器。离线时可以通过 `-DFETCHCONTENT_SOURCE_DIR_ASSIMP=/path/to/assimp-5.4.3` 指定已解压的源码。

## 实验入口

| 章节 | 实验 ID |
| --- | --- |
| Getting Started | `window`、`triangle`、`shaders`、`textures`、`transformations`、`coordinate`、`camera` |
| Lighting | `colors`、`basic_lighting`、`materials`、`lighting_maps`、`light_casters`、`multiple_lights` |
| Model Loading | `model_loading` |
| Advanced OpenGL | `depth_testing`、`stencil_testing`、`blending`、`face_culling`、`framebuffer` |

## 新增实验

在对应章节中新建目录，写一个 `Executor.cpp`，用 `learn_add_lesson` 声明 ID、源码和资源，然后在父目录加一行 `add_subdirectory(...)`。CMake 从这些声明生成执行器注册表。

```cmake
learn_add_lesson(my_experiment
    SOURCES Executor.cpp
    MODULES Rendering
    ASSETS shaders
)
```

复制完整的三角形示例、选择依赖和调试步骤见[新增章节和执行器](doc/adding-lessons.md)。原实验的学习建议见[章节对照与代码审阅](doc/learning-review.md)。
