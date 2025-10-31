#version 330 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture_diffuse1; // 纹理采样器

void main()
{
    FragColor = texture(texture_diffuse1, TexCoord);
}
