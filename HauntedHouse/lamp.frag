#version 430 core
// =====================================================================================
// lamp.frag - colour of the light-source cube
// LAB CODE  : Lab 5 - 6_multiple_lights.cpp -> lightCubeFS:  FragColor = vec4(1.0);
//             Lab 5 - 1_colors.cpp -> "uniform vec3 lightColor;"
//             -> the cube shows the light's CURRENT colour instead of always white, so the
//                flicker / colour change / horror red is visible on the light itself.
// =====================================================================================
out vec4 FragColor;

uniform vec3 lightColor;   // Lab 5 (1_colors): uniform vec3 lightColor;

void main()
{
    FragColor = vec4(lightColor, 1.0);   // Lab 5 (6_multiple_lights): FragColor = vec4(1.0);
}
