#version 460 core


in vec3 exNormal;
out vec4 outColor;

uniform vec3 Color;

void main(void) {

    vec3 N = normalize(exNormal);
    vec3 direction = normalize(vec3(1.0, 0.5, 0.25));
    float shade = 0.6 + 0.4 * dot(direction, N);

    outColor = vec4(Color * shade, 1.0);
}