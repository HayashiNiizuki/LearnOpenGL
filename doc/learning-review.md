# LearnOpenGL 章节对照与代码审阅

## Getting Started

窗口、三角形与 Shader 保留了初始化、顶点布局和 uniform 的练习，随后用纹理混合、矩阵和自由相机把这些步骤串起来。统一窗口代码以 framebuffer 的像素尺寸初始化 viewport，投影宽高比也取实时尺寸。可以把窗口从正方形拖成长方形，检查立方体在两个方向上的比例。[Coordinate Systems](https://learnopengl.com/Getting-started/Coordinate-Systems) · [Camera](https://learnopengl.com/Getting-started/Camera)

## Lighting

基础光照中的反射方向与视线点乘符合 Phong 镜面项。后续实验进一步区分了材质、漫反射与镜面贴图、衰减和多光源。适合固定光源与物体，只移动相机，观察环境光和漫反射保持稳定、镜面高光随视线变动。[Basic Lighting](https://learnopengl.com/Lighting/Basic-Lighting) · [Multiple Lights](https://learnopengl.com/Lighting/Multiple-lights)

Ubuntu 20.04 的 Mesa 在链接带结构体成员 sampler 的几个实验时崩溃。同一个 Shader 将漫反射和镜面贴图的 sampler 改为顶层 uniform 后可以正常运行，材质结构体仍保存高光指数。[Lighting Maps Shader](../src/C2_Lighting/04_Lighting_Maps/cube_shader/shader.fs)

Framebuffer 场景原本把视线与半程向量作点乘。Blinn–Phong 用表面法线与半程向量作点乘，镜面高光因此会随表面朝向变化。场景已修正公式，对 dot 结果取非负值，并在光位于背面时省略镜面项。代码还将镜面项与物体底色相乘，可以对比中性镜面色和彩色镜面色。[场景 Shader](../src/C4_Advanced_OpenGL/05_Framebuffer/shaders/normalTri/shader.fs) · [Advanced Lighting](https://learnopengl.com/Advanced-Lighting/Advanced-Lighting)

## Model Loading

`Model` 遍历 Assimp 节点并构造 `Mesh`，`Mesh` 再配置顶点属性、索引和材质纹理。这对背包 OBJ 足够。导入带层级变换的模型时，需要在 `processNode` 递归累积父节点和当前节点的变换，再应用到对应网格实例。可以用一个把两个子网格分别平移的 glTF 验证。此次合并还补上了切线数组存在性检查，并让纹理缓存保留当前材质槽的采样器语义。[Model.cpp](../framework/model/src/Model.cpp) · [Assimp](https://learnopengl.com/Model-Loading/Assimp)

## Advanced OpenGL

- **Depth testing**。深度 Shader 已把 `gl_FragCoord.z` 反推成线性深度，当前着色器和投影采用同一组 near/far。调裁剪面做实验时，可以将这两个值改成 uniform，让线性化与投影共用输入。对比原始深度、线性深度和普通材质输出，可以看出透视深度向近裁剪面集中。[Depth testing](https://learnopengl.com/Advanced-OpenGL/Depth-testing)
- **Stencil testing**。轮廓使用了两次绘制，第一次给正常模型写模板值，第二次用放大的模型和 `GL_NOTEQUAL` 画轮廓。调试时可单独切换深度测试，观察轮廓怎样被场景遮挡。[Stencil testing](https://learnopengl.com/Advanced-OpenGL/Stencil-testing)
- **Blending**。先画不透明物体，再让透明物体做深度测试、关闭深度写入并由远到近画，这个顺序适合当前的窗口平面。原来的 `std::map<float, …>` 会让等距窗口互相覆盖，两个相关实验已用稳定排序保留全部窗口。相交透明面仍可能需要拆分几何体，物体中心距离的排序只能近似每个像素的先后关系。[Blending](https://learnopengl.com/Advanced-OpenGL/Blending)
- **Face culling**。现有实验选择 `GL_FRONT`，适合观察剔除正面的结果。对常见的外表面网格，可对照默认的逆时针正面，用 `GL_BACK` 作基线，再改变三角形顶点顺序，观察同一张面如何从正面变成背面。[Face culling](https://learnopengl.com/Advanced-OpenGL/Face-culling)
- **Framebuffer**。当前代码把房间场景直接绘制到默认 framebuffer。下一步可以先创建 FBO、颜色纹理和深度附件，做完整性检查。第一遍将场景绘制到 FBO，第二遍回到 framebuffer 0 并用屏幕四边形采样颜色纹理。先对齐两遍的 viewport，再尝试反色或边缘检测。[场景入口](../src/C4_Advanced_OpenGL/05_Framebuffer/Executor.cpp) · [Framebuffers](https://learnopengl.com/Advanced-OpenGL/Framebuffers)
