# 新增章节和执行器

## 框架负责什么

`learnopengl <实验 ID>` 由 [唯一的 main](../app/Main.cpp) 查询 CMake 生成的注册表，创建窗口和 OpenGL 上下文，再调用选中的执行器。执行器分配本节资源，把逐帧绘制交给 `context.run(...)`，然后清理资源。框架负责处理窗口事件、Esc、视口缩放、每帧时间和交换缓冲区。

```mermaid
flowchart LR
    Spec["learn_add_lesson"] --> Registry["生成注册表"]
    Main["learnopengl main"] --> Registry
    Registry --> Executor["execute(context)"]
    Main --> Context["LessonContext"]
    Executor --> Context
    Context --> Window["共享 GLFW 主循环"]
    Window --> Frame["逐帧绘制回调"]
```

| 执行器需要的能力 | CMake 声明 | 公共头文件 |
| --- | --- | --- |
| 窗口、事件、帧时间、资源定位 | 自动链接 | `<learn/lesson/Context.h>` |
| Shader、Camera、相机控制、纹理 | `MODULES Rendering` | `<learn/rendering/Shader.h>`、`<learn/rendering/CameraControls.h>` 等 |
| Assimp 模型和 Mesh | `MODULES Model` | `<learn/model/Model.h>` |
| ImGui 面板 | `MODULES ImGui` | `<learn/imgui/ImGuiLayer.h>` |
| 直接调用 stb_image 做解码实验 | `MODULES ImageDecode` | `<stb_image.h>` |

`app/` 保存入口和注册表，`framework/` 保存按职责划分的库，`src/C*` 保存各章节的执行器、GLSL 和实验资源。已有模型或 ImGui 的用法可以参考[模型加载执行器](../src/C3_Model_Loading/03_Model/Executor.cpp)。

## 示例：新增一个随时间变化的三角形

### 1. 创建目录

现有章节里加一小节时，直接在该章下创建编号目录，并在该章的 `CMakeLists.txt` 加上一行 `add_subdirectory(01_Pulse_Triangle)`。本例演示新增一整章，先在 `src/CMakeLists.txt` 加 `add_subdirectory(C5_Experiments)`，再创建 `src/C5_Experiments/CMakeLists.txt`，内容是 `add_subdirectory(01_Pulse_Triangle)`。

```text
src/C5_Experiments/
├── CMakeLists.txt
└── 01_Pulse_Triangle/
    ├── CMakeLists.txt
    ├── Executor.cpp
    └── shaders/
        ├── triangle.vert
        └── triangle.frag
```

### 2. 在小节的 CMakeLists.txt 声明执行器

```cmake
learn_add_lesson(pulse_triangle
    TITLE "Pulse Triangle"
    SOURCES Executor.cpp
    MODULES Rendering
    ASSETS shaders
)
```

`pulse_triangle` 同时是 CLI 参数和 C++ 命名空间的最后一段。窗口默认为 800 × 600，需要时用 `WIDTH`、`HEIGHT` 和 `STENCIL_BITS` 调整。资源保持目录结构，构建时复制到 `bin/<配置>/assets/pulse_triangle/`。

### 3. 在 Executor.cpp 写一次初始化和逐帧绘制

```cpp
#include <learn/lesson/Context.h>
#include <learn/rendering/Shader.h>

#include <cmath>

namespace learn::lessons::pulse_triangle {

void execute(const LessonContext& context) {
  Shader shader(context.assetPath("shaders/triangle.vert"),
                context.assetPath("shaders/triangle.frag"));

  GLuint vao;
  glGenVertexArrays(1, &vao);
  context.run([&](const Frame& frame) {
    glClearColor(0.08f, 0.10f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader.use();
    const float intensity = 0.65f + 0.35f * std::sin(frame.elapsedSeconds);
    shader.setFloat("uIntensity", intensity);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
  });
  glDeleteVertexArrays(1, &vao);
}

}  // namespace learn::lessons::pulse_triangle
```

`shaders/triangle.vert` 使用 `gl_VertexID` 生成顶点。OpenGL Core Profile 仍需要绑定 VAO。

```glsl
#version 330 core

const vec2 positions[3] = vec2[3](
    vec2(-0.6, -0.5), vec2(0.6, -0.5), vec2(0.0, 0.6)
);

void main() {
    gl_Position = vec4(positions[gl_VertexID], 0.0, 1.0);
}
```

`shaders/triangle.frag` 使用执行器传入的强度。

```glsl
#version 330 core

uniform float uIntensity;
out vec4 color;

void main() {
    color = vec4(uIntensity * vec3(0.3, 0.7, 1.0), 1.0);
}
```

### 4. 构建与运行

首次配置按 [README](../README.md) 执行。已配置工程直接增量构建。

```powershell
cmake --build build/vs2022 --config Debug --target learnopengl
.\build\vs2022\bin\Debug\learnopengl.exe --list
.\build\vs2022\bin\Debug\learnopengl.exe pulse_triangle
```

```bash
cmake --build build/ubuntu --target learnopengl
./build/ubuntu/bin/Debug/learnopengl --list
./build/ubuntu/bin/Debug/learnopengl pulse_triangle
```

预期看到一个亮度周期变化的三角形。按 Esc 退出。Visual Studio 的启动项目仍是 `learnopengl`，调试参数填 `pulse_triangle`。只改 GLSL 或图片时，重新构建会同步变动的资源；退出再启动以重新加载 Shader。

## 写下一节时

- 将 Shader、VAO、纹理和实验状态放在 `execute` 内，绘制回调通过引用使用。退出渲染循环后可以删除手动创建的 OpenGL 对象，此时上下文仍有效。
- 构建投影用 `context.aspectRatio()`，动画用 `frame.elapsedSeconds`。实验专属按键可以在绘制回调里用 `frame.input.keyDown(GLFW_KEY_UP)` 等读取。
- 多个渲染 pass 按顺序写在同一个绘制回调内。Framebuffer 实验可以依次绑定离屏 FBO 和默认 framebuffer，由框架在整帧结束后统一交换缓冲区。
- 遇到实验间确实共用的逻辑，从对应的 `framework/` 模块添加能力。单个实验的顶点、GL 状态和 GLSL 放在这一节。

## 给实验加相机操作

链接 `Rendering` 后，在 `execute` 里创建相机和控制器。默认支持 WASD、E/C 升降、左键拖拽转向和滚轮前后移动。

```cpp
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
CameraControls controls(camera);
context.run([&](const Frame& frame) {
  controls.update(frame);
  const auto view = camera.GetViewMatrix();
  // 用 view 渲染本帧。
});
```

用了 ImGui 时，每帧先调用 `ui.beginFrame()`，再用 `controls.update(frame, ui.inputCapture())` 更新相机。UI 接管的鼠标或键盘输入会留给 UI。需要查看相机位置和朝向时，在 `ui.render()` 前调用 `ui.drawCameraPanel(camera)`。窗口负责收集光标和滚轮事件，执行器可以直接使用这一帧的输入数据。[Depth testing 执行器](../src/C4_Advanced_OpenGL/01_Depth_testing/Executor.cpp)
