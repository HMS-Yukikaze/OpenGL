#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"
#include "Model.h" // 引入 Model.h 以使用 TextureFromFile 函数
#include <vector>

class Cylinder {
public:
    Cylinder(
        float radius, 
        float height,
        unsigned int sectorCount,
        const std::string& texturePath);

    ~Cylinder();
    void Draw(Shader& shader, const glm::mat4& model);

private:
    void setupCylinder(const std::string& texturePath);
    void buildVertices();

private:
    unsigned int VAO, VBO, EBO;
    unsigned int textureID;

    float radius;
    float height;
    unsigned int sectorCount;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};
