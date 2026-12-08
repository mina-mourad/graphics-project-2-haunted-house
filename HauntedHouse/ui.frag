#version 430 core
// =====================================================================================
// ui.frag - button colour = label texture, turned yellow when the button is active
// LAB CODE : Lab 3 - main.cpp -> fragmentShaderSource
//   EXACT LAB 3:
//     uniform float u_Highlight; //Whether or not we want it yellow! 0 for no, 1 for yes
//     vec3 finalColor = mix(vColor, vec3(1.0, 1.0, 0.0), u_Highlight);
//     FragColor = vec4(finalColor, 1.0);
//   + Lab 5 textures recap: texture(sampler, TexCoord) instead of the vertex colour.
// =====================================================================================
in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D u_Texture;   // Lab 5 (textures recap)
uniform float u_Highlight;     // Lab 3

void main()
{
    vec3 texColor = texture(u_Texture, vTexCoord).rgb;
    vec3 finalColor = mix(texColor, vec3(1.0, 1.0, 0.0), u_Highlight);
    FragColor = vec4(finalColor, 1.0);
}
