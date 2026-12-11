#version 430 core

in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D u_Texture;
uniform float u_Highlight;

void main()
{
    vec3 texColor = texture(u_Texture, vTexCoord).rgb;
    vec3 finalColor = mix(texColor, vec3(1.0, 1.0, 0.0), u_Highlight);
    FragColor = vec4(finalColor, 1.0);
}
