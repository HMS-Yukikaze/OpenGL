#include "../include/Cylinder.h"
#include <cmath>
#include <glm/gtc/constants.hpp>
#include <iostream>

CylinderObject::CylinderObject(std::shared_ptr<Shader> shader, const std::string& texturePath)
    : Object{std::move(shader)}, 
    mesh_{std::make_unique<GLMesh>()},
    texture_{std::make_unique<Texture>(texturePath)}
    {}

void CylinderObject::init() {
    std::vector<float> vertices;
    // 参数设置
    const float radius = 0.5f;
    const float height = 1.0f;
    const int sectorCount = 36; // 圆周分割数
    const float halfHeight = height / 2.0f;

    float sectorStep = 2 * glm::pi<float>() / sectorCount;
    float sectorAngle;

    // 1. 顶部圆盖 (Y = +halfHeight)
    // 中心点
    vertices.push_back(0.0f); vertices.push_back(halfHeight); vertices.push_back(0.0f); // Pos
    vertices.push_back(0.5f); vertices.push_back(0.5f);                               // Tex (中心)
    
    std::vector<glm::vec3> topCircleVertices;
    for (int i = 0; i <= sectorCount; ++i) {
        sectorAngle = i * sectorStep;
        float x = radius * cos(sectorAngle);
        float z = radius * sin(sectorAngle);
        topCircleVertices.push_back(glm::vec3(x, halfHeight, z));

        // 顶点 (Pos)
        vertices.push_back(x); vertices.push_back(halfHeight); vertices.push_back(z); 
        // 纹理 (U, V) - 映射到圆
        float s = (x / radius) * 0.5f + 0.5f;
        float t = (z / radius) * 0.5f + 0.5f;
        vertices.push_back(s); vertices.push_back(t);
    }
    
    // 添加顶部三角形扇
    for(int i = 1; i <= sectorCount; ++i) {
        // Center, next_i, i
        // 索引 0 是圆心
        // 索引 1...sectorCount+1 是圆周顶点
        
        // 扇形面 1: Center, i+1, i
        vertices.insert(vertices.end(), vertices.begin(), vertices.begin() + 5); // 0: Center
        vertices.insert(vertices.end(), vertices.begin() + (i+1)*5, vertices.begin() + (i+1)*5 + 5); // i+1
        vertices.insert(vertices.end(), vertices.begin() + i*5, vertices.begin() + i*5 + 5); // i
    }
    
    // 移除圆心和圆周的重复数据
    vertices.erase(vertices.begin(), vertices.begin() + (sectorCount + 2) * 5);


    // 2. 底部圆盖 (Y = -halfHeight)
    // 中心点
    vertices.push_back(0.0f); vertices.push_back(-halfHeight); vertices.push_back(0.0f); // Pos
    vertices.push_back(0.5f); vertices.push_back(0.5f);                               // Tex (中心)
    
    for (int i = 0; i <= sectorCount; ++i) {
        sectorAngle = i * sectorStep;
        float x = radius * cos(sectorAngle);
        float z = radius * sin(sectorAngle);

        // 顶点 (Pos)
        vertices.push_back(x); vertices.push_back(-halfHeight); vertices.push_back(z); 
        // 纹理 (U, V)
        float s = (x / radius) * 0.5f + 0.5f;
        float t = (z / radius) * 0.5f + 0.5f;
        vertices.push_back(s); vertices.push_back(t);
    }

    // 添加底部三角形扇
    for(int i = 1; i <= sectorCount; ++i) {
        // Center, i, next_i
        // 索引 0 是圆心
        // 索引 1...sectorCount+1 是圆周顶点
        
        // 扇形面 1: Center, i, i+1 (逆时针绕法，确保朝外)
        vertices.insert(vertices.end(), vertices.begin(), vertices.begin() + 5); // 0: Center
        vertices.insert(vertices.end(), vertices.begin() + i*5, vertices.begin() + i*5 + 5); // i
        vertices.insert(vertices.end(), vertices.begin() + (i+1)*5, vertices.begin() + (i+1)*5 + 5); // i+1
    }
    
    // 移除圆心和圆周的重复数据
    vertices.erase(vertices.begin(), vertices.begin() + (sectorCount + 2) * 5);


    // 3. 侧面
    for (int i = 0; i < sectorCount; ++i) {
        sectorAngle = i * sectorStep;
        float nextSectorAngle = (i + 1) * sectorStep;

        float x1 = radius * cos(sectorAngle);
        float z1 = radius * sin(sectorAngle);
        
        float x2 = radius * cos(nextSectorAngle);
        float z2 = radius * sin(nextSectorAngle);
        
        // 纹理坐标 U 映射到侧面展开
        float u1 = (float)i / sectorCount;
        float u2 = (float)(i + 1) / sectorCount;

        // 四边形 (p1, p2, p4, p3) -> 两个三角形
        // p1: (x1, +h), u1, 1.0
        // p2: (x2, +h), u2, 1.0
        // p3: (x1, -h), u1, 0.0
        // p4: (x2, -h), u2, 0.0

        // Triangle 1: p1, p3, p4
        // p1 (Pos)
        vertices.push_back(x1); vertices.push_back(halfHeight); vertices.push_back(z1); 
        // p1 (Tex)
        vertices.push_back(u1); vertices.push_back(1.0f); 

        // p3 (Pos)
        vertices.push_back(x1); vertices.push_back(-halfHeight); vertices.push_back(z1); 
        // p3 (Tex)
        vertices.push_back(u1); vertices.push_back(0.0f);

        // p4 (Pos)
        vertices.push_back(x2); vertices.push_back(-halfHeight); vertices.push_back(z2); 
        // p4 (Tex)
        vertices.push_back(u2); vertices.push_back(0.0f);

        // Triangle 2: p1, p4, p2
        // p1 (Pos)
        vertices.push_back(x1); vertices.push_back(halfHeight); vertices.push_back(z1); 
        // p1 (Tex)
        vertices.push_back(u1); vertices.push_back(1.0f);

        // p4 (Pos)
        vertices.push_back(x2); vertices.push_back(-halfHeight); vertices.push_back(z2); 
        // p4 (Tex)
        vertices.push_back(u2); vertices.push_back(0.0f);

        // p2 (Pos)
        vertices.push_back(x2); vertices.push_back(halfHeight); vertices.push_back(z2); 
        // p2 (Tex)
        vertices.push_back(u2); vertices.push_back(1.0f);
    }
    
    // 存储最终顶点数量 (每个顶点 5 个 float)
    vertexCount_ = vertices.size() / 5;

    // 设置VAO/VBO
    glGenVertexArrays(1, &mesh_->VAO);
    glGenBuffers(1, &mesh_->VBO);

    glBindVertexArray(mesh_->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, mesh_->VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // 位置属性 (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // 纹理坐标属性 (location = 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    //glBindVertexArray(0);
}

void CylinderObject::draw(const glm::mat4& view, const glm::mat4& projection) {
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
