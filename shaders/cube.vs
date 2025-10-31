#version 330 core

layout (location = 0) in vec3 aPos;       // 顶点位置
layout (location = 1) in vec3 aNormal;    // 法线（可忽略）
layout (location = 2) in vec2 aTexCoord;  // 纹理坐标

out vec2 TexCoord;  // 传给片段着色器

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    TexCoord = aTexCoord; // 直接传递纹理坐标
}
