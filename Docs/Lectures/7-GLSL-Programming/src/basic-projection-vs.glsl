// STEP 2 - Projection
// Copyright (c) 2015-26 by Carlos Martinho

#version 460 core

uniform mat4 ModelMatrix;
layout(std140) uniform Camera {
    mat4 ViewMatrix;
    mat4 ProjectionMatrix;
};

in vec3 inPosition;

void main(void)
{
    vec4 mcPosition = vec4(inPosition.x, 0.0, inPosition.z, 1.0);
    // vec4 mcPosition = vec4(vec3(1.0, 0.0, 1.0) * inPosition, 1.0);
    // mcPosition.xyz = mcPosition.zxy; // swizzling
    gl_Position = ProjectionMatrix * ViewMatrix * ModelMatrix * mcPosition;
}

//	Alternative using a scale matrix
	// mat4 S = mat4(1.0); // Identity Matrix
	// S[1][1] = 0.0;
	// mcPosition = S * mcPosition;
