#version 430 core
// =====================================================================================
// model.vert - vertex shader for EVERY lit object (imported models, floor, walls, ceiling)
// -------------------------------------------------------------------------------------
// REQUIREMENT : "Use OpenGL 3.3 or later in the core profile, with your own vertex and
//               fragment shaders." / "Lighting must be calculated in your shaders"
// LAB CODE    : Lab 5 - 6_multiple_lights.cpp -> lightingVS   (copied exactly)
//               Lab 4 - model.vert (same attribute layout 0/1/2 that mesh.h sets up)
// EXACT LAB 5 :
//   FragPos = vec3(model * vec4(aPos, 1.0));
//   Normal = mat3(transpose(inverse(model))) * aNormal;
//   TexCoords = aTexCoords;
//   gl_Position = projection * view * vec4(FragPos, 1.0);
// OUTSIDE LAB #8 : "uvScale" (1 uniform, 1 multiply) so the floor / wall textures can
//                  repeat (tile) across a big room instead of being stretched once.
// =====================================================================================
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform vec2 uvScale;   // >>> OUTSIDE LAB #8 (texture tiling) <<<

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoords = aTexCoords * uvScale;   // Lab 5: TexCoords = aTexCoords;  (* uvScale = OUTSIDE LAB #8)

    gl_Position = projection * view * vec4(FragPos, 1.0);
}
