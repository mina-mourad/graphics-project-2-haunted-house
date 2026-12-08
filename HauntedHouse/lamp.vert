#version 430 core
// =====================================================================================
// lamp.vert - draws the small glowing cube that shows WHERE each point light is
//             (candle flames / floating ghost orbs). Never lit.
// LAB CODE  : Lab 5 - 6_multiple_lights.cpp -> lightCubeVS   (copied exactly)
// =====================================================================================
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
