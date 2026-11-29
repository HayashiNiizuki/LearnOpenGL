#include <learn/lesson/Context.h>
#include <learn/rendering/CameraControls.h>
#include <learn/model/Model.h>
#include <learn/rendering/Shader.h>

#include <learn/imgui/ImGuiLayer.h>

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

namespace learn::lessons::depth_testing {

void execute(const LessonContext& context) {
  Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
  CameraControls controls(camera);

  GLFWwindow* window = context.window();

  learn::ImGuiLayer ui(window, context.assetPath("imgui.ini"), context.assetPath("resources/NotoSansSC-Medium.otf"), 30.0f);

  // configure global opengl state
  // -----------------------------
  glEnable(GL_DEPTH_TEST);

  learn::Shader ourShader(context.assetPath("model_loading/shader.vs"),
                   context.assetPath("model_loading/shader.fs"));
  learn::Model ourModel(context.assetPath("resources/backpack.obj"));

  context.run([&](const Frame& frame) {
    ui.beginFrame();
    controls.update(frame, ui.inputCapture());

    // render
    // ------
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // don't forget to enable shader before setting uniforms
    ourShader.use();

    // view/projection transformations
    glm::mat4 projection =
        glm::perspective(glm::radians(camera.Zoom), context.aspectRatio(), 0.1f, 100.0f);
    glm::mat4 view = camera.GetViewMatrix();
    ourShader.setMat4("projection", projection);
    ourShader.setMat4("view", view);

    // render the loaded model
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));  // translate it down so it's at the center of the scene
    model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));      // it's a bit too big for our scene, so scale it down
    ourShader.setMat4("model", model);
    ourModel.Draw(ourShader);

    ui.drawCameraPanel(camera);

    // 渲染
    ui.render();

  });

}

}  // namespace learn::lessons::depth_testing
