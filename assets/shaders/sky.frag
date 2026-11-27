#version 330 core

in  vec3 vDir;
layout(location = 0) out vec3 outColor;

uniform vec3 uLightDir;

void main() {
    vec3 d = normalize(vDir);

    vec3 zenith  = vec3(0.08, 0.35, 0.72);
    vec3 horizon = vec3(0.55, 0.72, 0.90);
    vec3 ground  = vec3(0.35, 0.28, 0.20);

    vec3 sky;
    if (d.y >= 0.0)
        sky = mix(horizon, zenith, pow(d.y, 0.4));
    else
        sky = mix(horizon, ground, min(-d.y * 5.0, 1.0));

    // Sun disc
    float sun = pow(max(dot(d, -uLightDir), 0.0), 128.0);
    sky += vec3(1.0, 0.92, 0.70) * sun;

    outColor = sky;
}
