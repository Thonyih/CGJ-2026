// STEP 7 - Vertex color defined by model space normal.
// Copyright (c) 2015-26 by Carlos Martinho

#version 460 core

uniform mat4 ModelMatrix;
uniform mat3 NormalMatrix;
layout(std140) uniform Camera {
    mat4 ViewMatrix;
    mat4 ProjectionMatrix;
};

in vec3 inPosition;
in vec3 inNormal;
out vec3 exNormal;

void main(void)
{
    exNormal = inNormal;
    // exNormal = NormalMatrix * inNormal; // Eye Space

    vec4 mcPosition = vec4(inPosition, 1.0);
    gl_Position = ProjectionMatrix * ViewMatrix * ModelMatrix * mcPosition;
}
