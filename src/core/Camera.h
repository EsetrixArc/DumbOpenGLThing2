#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct CameraState {
    float yaw   = -90.f;
    float pitch = 0.f;

    double MouseX, MouseY;
    float sensitivity = 0.1f;

    glm::vec3 pos;
    glm::vec3 Front;

    float MoveSpeed  = 8.f;
    float velY       = 0.f;
    bool  onGround   = false;
    bool  editorMode = false;

    void Move(glm::vec3 direct, float dt) {
        if (glm::length(direct) < 0.001f) return;
        glm::vec3 velocity = (direct * MoveSpeed) * dt;
        pos += glm::normalize(velocity);
    }

    glm::vec3 Right() {
        glm::vec3 right = glm::cross(Front, glm::vec3(0.f, 1.f, 0.f));
        if (glm::length(right) < 0.001f)
            return glm::vec3(1.f, 0.f, 0.f);
        return glm::normalize(right);
    }

    glm::vec3 lightDir  = glm::normalize(glm::vec3(-0.5f, -1.f, -0.3f));
    glm::mat4 lightProj = glm::ortho(-40.f, 40.f, -40.f, 40.f, 1.f, 80.f);
    glm::mat4 lightView = glm::lookAt(
        glm::normalize(glm::vec3(0.5f, 1.f, 0.3f)) * 50.f,
        glm::vec3(0),
        glm::vec3(0.f, 1.f, 0.f)
    );
    glm::mat4 lightSpace = lightProj * lightView;
};

extern CameraState Camera;
