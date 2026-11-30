// STEP 8 - Combining all together.
// Copyright (c) 2015-26 by Carlos Martinho

#version 460 core

uniform mat4 ModelMatrix;
layout(std140) uniform Camera
{
    mat4 ViewMatrix;
    mat4 ProjectionMatrix;
};

uniform float Time0_1;
const float PI = 3.141592;

in vec3 inPosition;
in vec3 inNormal;

out vec3 exNormal;

void main(void)
{
    exNormal = inNormal;

    vec4 mcPosition = vec4(inPosition, 1.0);

    mcPosition.y = inPosition.y * 0.5 + (
        sin(mcPosition.x * 2.0 + Time0_1 * 2.0 * PI) +
        sin(mcPosition.x * 0.5 + Time0_1 * 4.0 * PI)
    ) * 0.5;
    gl_Position = ProjectionMatrix * ViewMatrix * ModelMatrix * mcPosition;
}
