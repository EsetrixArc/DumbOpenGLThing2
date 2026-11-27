#include "../Renderer.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void render(GLuint prog, const Object& obj) {
    glm::mat4 model(1.f);
    model = glm::translate(model, obj.pos);
    model = glm::rotate(model, glm::radians(obj.orientation.x), {1,0,0});
    model = glm::rotate(model, glm::radians(obj.orientation.y), {0,1,0});
    model = glm::rotate(model, glm::radians(obj.orientation.z), {0,0,1});
    model = glm::scale(model, obj.scale);
    glUniformMatrix4fv(glGetUniformLocation(prog, "uModel"), 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(obj.mesh->vao);
    glDrawElements(GL_TRIANGLES, obj.mesh->indexCount, GL_UNSIGNED_INT, 0);
}
