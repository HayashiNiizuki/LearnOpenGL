#include <learn/lesson/Context.h>
#include <learn/rendering/Shader.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace learn::lessons::shaders {

const float OFFSET = 0.25f;

void execute(const LessonContext& context) {

    // vertexs and indices
    float vertexes[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f,  -0.5f, 0.0f,
        0.5f,  0.52f,  0.0f,
    };

    unsigned int VAO, VBO;
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexes), vertexes, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    learn::Shader myShader(context.assetPath("shader_files/shader.vs"), context.assetPath("shader_files/shader.fs"));

    context.run([&](const Frame&) {

        // render
        // ------
        glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        myShader.use();
        myShader.setFloat("offset", OFFSET);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);
    });

}

}  // namespace learn::lessons::shaders
