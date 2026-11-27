#version 330 core

layout(location = 0) out vec3 outColor;

in vec3 oColor;
in vec3 vNormal;
in vec4 vLightPos;

uniform sampler2DShadow uShadowMap;
uniform vec3            uLightDir;

float shadow(vec4 lightPos, vec3 N) {
    vec3 p = lightPos.xyz / lightPos.w;
    p = p * 0.5 + 0.5;
    if (p.z > 1.0) return 1.0;

    float bias = max(0.005 * (1.0 - dot(N, -uLightDir)), 0.0005);
    vec2  texel = 1.0 / vec2(textureSize(uShadowMap, 0));

    float s = 0.0;
    for (int x = -2; x <= 2; x++)
        for (int y = -2; y <= 2; y++)
            s += texture(uShadowMap, vec3(p.xy + vec2(x, y) * texel, p.z - bias));
    return s / 25.0;
}

void main() {
    vec3  N    = normalize(vNormal);
    float diff = max(dot(N, -uLightDir), 0.0);
    float lit  = shadow(vLightPos, N);
    outColor   = oColor * (0.2 + 0.8 * diff * lit);
}
