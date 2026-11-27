#version 330 core
layout (location = 0) in vec3 aPos;

uniform mat4 uView;
uniform mat4 uProj;

out vec3 vDir;

void main() {
    vDir = aPos;
    // Strip translation from view — cube moves with camera
    // Set z = w so depth is clamped to 1.0 (behind all scene geometry)
    vec4 pos = uProj * mat4(mat3(uView)) * vec4(aPos, 1.0);
    gl_Position = pos.xyww;
}
