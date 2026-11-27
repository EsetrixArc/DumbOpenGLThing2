#include "../Skybox.h"
#include <Shaders.h>
#include <glm/gtc/type_ptr.hpp>

// Unit cube: 8 corners
static const float skyVerts[] = {
    -1,-1,-1,
     1,-1,-1,
     1, 1,-1,
    -1, 1,-1,
    -1,-1, 1,
     1,-1, 1,
     1, 1, 1,
    -1, 1, 1,
};

static const GLuint skyIdx[] = {
    4,5,6,  6,7,4,   // front  (+Z)
    1,0,3,  3,2,1,   // back   (-Z)
    0,4,7,  7,3,0,   // left   (-X)
    5,1,2,  2,6,5,   // right  (+X)
    7,6,2,  2,3,7,   // top    (+Y)
    0,1,5,  5,4,0,   // bottom (-Y)
};

Skybox createSkybox(const std::string& vertPath, const std::string& fragPath) {
    Skybox sky;
    sky.prog = createShaderProgram(vertPath, fragPath);

    glGenVertexArrays(1, &sky.vao);
    glBindVertexArray(sky.vao);

    glGenBuffers(1, &sky.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, sky.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyVerts), skyVerts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &sky.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sky.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(skyIdx), skyIdx, GL_STATIC_DRAW);

    glBindVertexArray(0);
    return sky;
}

void renderSkybox(const Skybox& sky, const glm::mat4& view, const glm::mat4& proj, const glm::vec3& lightDir) {
    glDepthFunc(GL_LEQUAL);
    glUseProgram(sky.prog);
    glUniformMatrix4fv(glGetUniformLocation(sky.prog, "uView"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(sky.prog, "uProj"), 1, GL_FALSE, glm::value_ptr(proj));
    glUniform3fv(glGetUniformLocation(sky.prog, "uLightDir"), 1, glm::value_ptr(lightDir));
    glBindVertexArray(sky.vao);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glDepthFunc(GL_LESS);
}

void destroySkybox(Skybox& sky) {
    glDeleteVertexArrays(1, &sky.vao);
    glDeleteBuffers(1, &sky.vbo);
    glDeleteBuffers(1, &sky.ebo);
    glDeleteProgram(sky.prog);
}
