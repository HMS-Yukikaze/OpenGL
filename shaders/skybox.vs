#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoords = aPos;
    // 1. 移除视图矩阵的平移分量，确保天空盒不移动
    mat4 viewNoTranslate = mat4(mat3(view));
    vec4 pos = projection * viewNoTranslate * vec4(aPos, 1.0);
    
    // 2. 将 gl_Position.z 设置为 gl_Position.w，保证深度值为 1.0
    // 这将把天空盒推到最远端，并且在 z=w 时，深度测试(GL_LEQUAL)会通过。
    gl_Position = pos.xyww;
}
