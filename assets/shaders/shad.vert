#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uViewProj;
uniform mat4 uLightSpace;

out vec3 oColor;
out vec3 vNormal;
out vec4 vLightPos;

void main() {
    vec4 world = uModel * vec4(aPos, 1.0);
    gl_Position = uViewProj * world;
    oColor      = aColor;
    vNormal     = mat3(transpose(inverse(uModel))) * aNormal;
    vLightPos   = uLightSpace * world;
}
