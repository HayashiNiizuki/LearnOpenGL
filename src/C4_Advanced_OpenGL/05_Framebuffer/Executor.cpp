#include <learn/lesson/Context.h>
#include <cstddef>
#include <iostream>

#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learn/rendering/CameraControls.h>
#include <learn/rendering/Shader.h>

namespace learn::lessons::framebuffer {

void execute(const LessonContext& context) {
  Camera camera(glm::vec3(0.0f, 0.0f, 1.8f));
  CameraControls controls(camera, CameraControls::Movement::Fly, false);

  glEnable(GL_DEPTH_TEST);

  // clang-format off
  float floorVertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f,  1.0f,

    -0.5f, -0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, -1.0f,  0.0f
  };

  float rightVerticles[] = {
     0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
  };
  
  float leftVerticles[] = {
    -0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
  };

  float lightVerticles[] = {
    -0.25f, 0.49999f, -0.25f,  0.0f, -1.0f,  0.0f,
     0.25f, 0.49999f, -0.25f,  0.0f, -1.0f,  0.0f,
     0.25f, 0.49999f,  0.25f,  0.0f, -1.0f,  0.0f,
     0.25f, 0.49999f,  0.25f,  0.0f, -1.0f,  0.0f,
    -0.25f, 0.49999f,  0.25f,  0.0f, -1.0f,  0.0f,
    -0.25f, 0.49999f, -0.25f,  0.0f, -1.0f,  0.0f,
  };

  float *vertexBufferData[] = {floorVertices, leftVerticles, rightVerticles};
  unsigned int vertexSize[] = {sizeof(floorVertices), sizeof(leftVerticles), sizeof(rightVerticles)};
  // clang-format on

  unsigned int planeVAOs[3], planeVBOs[3];
  glGenVertexArrays(3, planeVAOs);
  glGenBuffers(3, planeVBOs);

  for (int i = 0; i < 3; i++) {
    glBindVertexArray(planeVAOs[i]);
    glBindBuffer(GL_ARRAY_BUFFER, planeVBOs[i]);
    glBufferData(GL_ARRAY_BUFFER, vertexSize[i], vertexBufferData[i], GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
  }

  unsigned int lightVAO, lightVBO;
  glGenVertexArrays(1, &lightVAO);
  glGenBuffers(1, &lightVBO);

  glBindVertexArray(lightVAO);
  glBindBuffer(GL_ARRAY_BUFFER, lightVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(lightVerticles), lightVerticles, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  learn::Shader triShader(context.assetPath("shaders/normalTri/shader.vs"), context.assetPath("shaders/normalTri/shader.fs"));
  learn::Shader lightShader(context.assetPath("shaders/light/shader.vs"), context.assetPath("shaders/light/shader.fs"));

  context.run([&](const Frame& frame) {
    controls.update(frame);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), context.aspectRatio(), 0.1f, 1000.0f);
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);

    triShader.use();
    triShader.setMat4("model", model);
    triShader.setMat4("view", view);
    triShader.setMat4("projection", projection);
    triShader.setVec3("lightPos", 0.f, 0.49999f, 0.f);
    triShader.setVec3("lightColor", 1.f, 1.0f, 1.f);
    triShader.setVec3("viewPos", camera.Position);
    triShader.setVec3("material.ambient", glm::vec3(0.05, 0.05, 0.05));
    triShader.setVec3("material.diffuse", glm::vec3(0.55, 0.55, 0.55));
    triShader.setVec3("material.specular", glm::vec3(0.7, 0.7, 0.7));
    triShader.setFloat("material.shininess", 32.0f);

    glBindVertexArray(planeVAOs[0]);
    triShader.setVec3("objColor", 0.725, 0.71, 0.68);
    glDrawArrays(GL_TRIANGLES, 0, 18);

    glBindVertexArray(planeVAOs[1]);
    triShader.setVec3("objColor", 0.63, 0.065, 0.05);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(planeVAOs[2]);
    triShader.setVec3("objColor", 0.14, 0.45, 0.091);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    lightShader.use();
    lightShader.setMat4("model", model);
    lightShader.setMat4("view", view);
    lightShader.setMat4("projection", projection);

    glBindVertexArray(lightVAO);
    lightShader.setVec3("objColor", 1., 1., 1.);
    glDrawArrays(GL_TRIANGLES, 0, 6);

  });

}

}  // namespace learn::lessons::framebuffer
