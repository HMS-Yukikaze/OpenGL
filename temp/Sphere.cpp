#include "../include/Sphere.h"
#include <cmath>
#include <glm/gtc/constants.hpp>

SphereObject::SphereObject(std::shared_ptr<Shader> shader, const std::string& texturePath)
    : Object{std::move(shader)}, 
    mesh_{std::make_unique<GLMesh>()},
    texture_{std::make_unique<Texture>(texturePath)}
    {}

void SphereObject::init() {
    std::vector<float> vertices;
    // 参数设置
    const float radius = 0.5f;
    const int sectorCount = 36; // 经度分割数
    const int stackCount = 18;  // 纬度分割数
    
    float x, y, z, xy; // 临时变量
    float nx, ny, nz;  // 法线（这里不需要，但保留结构）
    float s, t;        // 纹理坐标

    // 顶点数据生成 (位置: 3, 法线: 3, 纹理: 2) -> 8 float/vertex
    // 但是我们的Shader只接收 Pos(3) + Tex(2) -> 5 float/vertex
    
    float sectorStep = 2 * glm::pi<float>() / sectorCount;
    float stackStep = glm::pi<float>() / stackCount;
    float sectorAngle, stackAngle;

    for (int i = 0; i <= stackCount; ++i) {
        stackAngle = glm::pi<float>() / 2 - i * stackStep; // 从 +90 到 -90 度
        xy = radius * cos(stackAngle);                     // 当前圆的半径
        z = radius * sin(stackAngle);                      // Z 坐标

        // 从 0 到 360 度
        for (int j = 0; j <= sectorCount; ++j) {
            sectorAngle = j * sectorStep;

            // 顶点位置 (x, y, z)
            x = xy * cos(sectorAngle); // X 坐标
            y = xy * sin(sectorAngle); // Y 坐标
            
            // 注意：OpenGL是右手坐标系，这里使用 Y 向上, Z 向前/后，和标准球坐标系不同
            // 如果希望 Z 向上，则需要调整
            
            // 位置
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
            
            // 纹理坐标 (s, t)
            s = (float)j / sectorCount;
            t = (float)i / stackCount;
            vertices.push_back(s);
            vertices.push_back(t);
        }
    }
    
    // 将四边形转化为三角形
    std::vector<float> finalVertices;
    int k1, k2;
    for (int i = 0; i < stackCount; ++i) {
        k1 = i * (sectorCount + 1); // 当前纬度的起始索引
        k2 = (i + 1) * (sectorCount + 1); // 下一纬度的起始索引

        for (int j = 0; j < sectorCount; ++j, ++k1, ++k2) {
            // k1, k1+1, k2
            // k2, k1+1, k2+1
            
            // 6个顶点数据
            // k1, k2, k1+1 (三角面 1)
            // (k1: 0, k2: 1)
            finalVertices.insert(finalVertices.end(), vertices.begin() + k1 * 5, vertices.begin() + k1 * 5 + 5);
            finalVertices.insert(finalVertices.end(), vertices.begin() + k2 * 5, vertices.begin() + k2 * 5 + 5);
            finalVertices.insert(finalVertices.end(), vertices.begin() + (k1 + 1) * 5, vertices.begin() + (k1 + 1) * 5 + 5);
            
            // k1+1, k2, k2+1 (三角面 2)
            // (k1+1: 2, k2: 1)
            finalVertices.insert(finalVertices.end(), vertices.begin() + (k1 + 1) * 5, vertices.begin() + (k1 + 1) * 5 + 5);
            finalVertices.insert(finalVertices.end(), vertices.begin() + k2 * 5, vertices.begin() + k2 * 5 + 5);
            finalVertices.insert(finalVertices.end(), vertices.begin() + (k2 + 1) * 5, vertices.begin() + (k2 + 1) * 5 + 5);
        }
    }
    
    // 存储最终顶点数量
    vertexCount_ = finalVertices.size() / 5; 

    // 设置VAO/VBO
    glGenVertexArrays(1, &mesh_->VAO);
    glGenBuffers(1, &mesh_->VBO);

    glBindVertexArray(mesh_->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, mesh_->VBO);
    glBufferData(GL_ARRAY_BUFFER, finalVertices.size() * sizeof(float), finalVertices.data(), GL_STATIC_DRAW);

    // 位置属性 (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // 纹理坐标属性 (location = 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    //glBindVertexArray(0);
}

void SphereObject::draw(const glm::mat4& view, const glm::mat4& projection) {
    shader_->use();
    glm::mat4 model = modelMatrix();
    shader_->setMat4("model", model);
    shader_->setMat4("view", view);
    shader_->setMat4("projection", projection);
    shader_->setVec3("color", color);

    if (texture_)
    {
        glActiveTexture(GL_TEXTURE0);
        texture_->bind();
        shader_->setInt("texture1", 0); // 对应 shader 采样器
    }

    glBindVertexArray(mesh_->VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount_);
}
