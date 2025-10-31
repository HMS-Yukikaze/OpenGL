#ifndef CUBE_H
#define CUBE_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"
#include "Model.h" // 引入 Model.h 以使用 TextureFromFile 函数

class Cube
{
public:
    /**
     * @brief 构造函数：加载纹理并设置 VAO/VBO
     * @param texturePath 纹理文件的路径
     */
    Cube(const std::string& texturePath);
    
    /**
     * @brief 渲染立方体
     * @param shader 立方体专用的着色器
     * @param model 立方体的模型矩阵
     */
    void Draw(Shader& shader, const glm::mat4& model);
    
    // 析构函数：清理资源
    ~Cube();

private:
    unsigned int cubeVAO, cubeVBO;
    unsigned int cubeTextureID;

    // 设置立方体几何体
    void setupCube(const std::string& texturePath);
};

#endif // CUBE_H
