#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 pos, color, normal;
};

struct Mesh {
    GLuint   vao;
    GLsizei  indexCount;
    GLuint   vbo;
    GLuint   ebo;
};

struct Object {
    Mesh*     mesh;
    glm::vec3 pos;
    glm::vec3 scale;
    glm::vec3 orientation;
};

Mesh createMesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices);
