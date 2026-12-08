#version 430 core
// =====================================================================================
// ui.vert - 2D on-screen buttons (Top / Front / Side / Perspective) and the "Press E" hint
// -------------------------------------------------------------------------------------
// REQUIREMENT : "The screen must show four separate buttons that can be pressed using the
//               keyboard keys (combination of keyboard and mouse buttons is acceptable)."
// LAB CODE    : Lab 3 - main.cpp -> vertexShaderSource   (2D shape moved by u_Transform)
//   EXACT LAB 3:
//     layout (location = 0) in vec3 aPos;
//     layout (location = 1) in vec3 aColor;
//     out vec3 vColor;
//     uniform mat4 u_Transform;
//     void main() { gl_Position = u_Transform * vec4(aPos, 1.0); vColor = aColor; }
//   CHANGE: attribute 1 is a texture coordinate instead of a colour (Lab 5 textures recap:
//           "each vertex gets a texture coordinate") so the button shows its label image.
// =====================================================================================
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 vTexCoord;

uniform mat4 u_Transform;

void main()
{
    gl_Position = u_Transform * vec4(aPos, 1.0);
    vTexCoord = aTexCoord;
}
