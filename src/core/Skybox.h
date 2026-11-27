#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <string>

struct Skybox {
    GLuint vao, vbo, ebo;
    GLuint prog;
};

Skybox createSkybox(const std::string& vertPath, const std::string& fragPath);
void   renderSkybox(const Skybox& sky, const glm::mat4& view, const glm::mat4& proj, const glm::vec3& lightDir);
void   destroySkybox(Skybox& sky);
