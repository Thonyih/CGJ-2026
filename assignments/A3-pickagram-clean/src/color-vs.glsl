#version 460 core

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;

out vec3 exNormal;

uniform mat4 ModelMatrix;

layout(std140) uniform Camera {
    mat4 ViewMatrix;
    mat4 ProjectionMatrix;
};

void main(void) {
    gl_Position = ProjectionMatrix * ViewMatrix * ModelMatrix * vec4(inPosition, 1.0);
    exNormal = inNormal;
}