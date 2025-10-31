#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoords;
layout (location = 2) in vec3 aNormal; // 接收法线属性

// 输出到片段着色器
out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos; // 世界空间中的片段位置

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix; // 法线变换矩阵 (model的逆转置)

void main()
{
    // 计算世界空间中的位置
    FragPos = vec3(model * vec4(aPos, 1.0)); 
    
    // 计算法线 (使用法线矩阵转换到世界空间)
    Normal = normalMatrix * aNormal; 

    TexCoords = aTexCoords;
    
    // ----------------------------------------------------------------
    // 修复：必须包含 model 矩阵，否则物体将绘制在世界原点！
    // ----------------------------------------------------------------
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
