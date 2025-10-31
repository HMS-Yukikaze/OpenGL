#include "../include/Cylinder.h"
#include <cmath>
#include <glm/gtc/constants.hpp>
#include <iostream>


Cylinder::Cylinder(float radius, float height, unsigned int sectorCount, const std::string& texturePath)
    : radius(radius), height(height), sectorCount(sectorCount)
{
    buildVertices();
    setupCylinder(texturePath);
}

Cylinder::~Cylinder() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteTextures(1, &textureID);
}

void Cylinder::buildVertices() {
    const float PI = glm::pi<float>();
    float halfHeight = height / 2.0f;

    // =======================
    // 侧面
    // =======================
    for (unsigned int i = 0; i <= sectorCount; ++i) {
        float theta = 2.0f * PI * i / sectorCount;
        float x = radius * cos(theta);
        float z = radius * sin(theta);

        // 上顶点
        vertices.push_back(x);          // x
        vertices.push_back(halfHeight); // y
        vertices.push_back(z);          // z
        vertices.push_back((float)i / sectorCount); // u
        vertices.push_back(1.0f);                     // v
        vertices.push_back(x);         // normal x
        vertices.push_back(0.0f);      // normal y
        vertices.push_back(z);         // normal z

        // 下顶点
        vertices.push_back(x);
        vertices.push_back(-halfHeight);
        vertices.push_back(z);
        vertices.push_back((float)i / sectorCount);
        vertices.push_back(0.0f);
        vertices.push_back(x);
        vertices.push_back(0.0f);
        vertices.push_back(z);
    }

    // 索引：侧面
    for (unsigned int i = 0; i < sectorCount; ++i) {
        unsigned int k1 = i * 2;
        unsigned int k2 = k1 + 1;
        unsigned int k3 = k1 + 2;
        unsigned int k4 = k1 + 3;

        indices.push_back(k1);
        indices.push_back(k3);
        indices.push_back(k2);

        indices.push_back(k2);
        indices.push_back(k3);
        indices.push_back(k4);
    }

    // =======================
    // 顶盖和底盖
    // =======================
    // 顶盖中心顶点
    unsigned int topCenterIndex = (unsigned int)(vertices.size() / 8);
    vertices.push_back(0.0f);
    vertices.push_back(halfHeight);
    vertices.push_back(0.0f);
    vertices.push_back(0.5f);
    vertices.push_back(0.5f);
    vertices.push_back(0.0f);
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);

    // 顶盖周围顶点
    for (unsigned int i = 0; i <= sectorCount; ++i) {
        float theta = 2.0f * PI * i / sectorCount;
        float x = radius * cos(theta);
        float z = radius * sin(theta);
        vertices.push_back(x);
        vertices.push_back(halfHeight);
        vertices.push_back(z);
        vertices.push_back(0.5f + cos(theta) * 0.5f);
        vertices.push_back(0.5f + sin(theta) * 0.5f);
        vertices.push_back(0.0f);
        vertices.push_back(1.0f);
        vertices.push_back(0.0f);
    }

    // 顶盖索引
    for (unsigned int i = 0; i < sectorCount; ++i) {
        indices.push_back(topCenterIndex);
        indices.push_back(topCenterIndex + i + 1);
        indices.push_back(topCenterIndex + i + 2);
    }

    // 底盖中心顶点
    unsigned int bottomCenterIndex = (unsigned int)(vertices.size() / 8);
    vertices.push_back(0.0f);
    vertices.push_back(-halfHeight);
    vertices.push_back(0.0f);
    vertices.push_back(0.5f);
    vertices.push_back(0.5f);
    vertices.push_back(0.0f);
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);

    // 底盖周围顶点
    for (unsigned int i = 0; i <= sectorCount; ++i) {
        float theta = 2.0f * PI * i / sectorCount;
        float x = radius * cos(theta);
        float z = radius * sin(theta);
        vertices.push_back(x);
        vertices.push_back(-halfHeight);
        vertices.push_back(z);
        vertices.push_back(0.5f + cos(theta) * 0.5f);
        vertices.push_back(0.5f + sin(theta) * 0.5f);
        vertices.push_back(0.0f);
        vertices.push_back(-1.0f);
        vertices.push_back(0.0f);
    }

    // 底盖索引
    for (unsigned int i = 0; i < sectorCount; ++i) {
        indices.push_back(bottomCenterIndex);
        indices.push_back(bottomCenterIndex + i + 2);
        indices.push_back(bottomCenterIndex + i + 1);
    }
}
void Cylinder::setupCylinder(const std::string& texturePath) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // pos(3)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texcoord(2)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // normal(3)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    textureID = TextureFromFile(texturePath.c_str(), "res", false);
}



void Cylinder::Draw(Shader& shader, const glm::mat4& model) {
    shader.setMat4("model", model);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

