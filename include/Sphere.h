#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>
#include <string>

#include <stb_image.h>
#include "Shader.h"
#include "Model.h"

// 球体几何体和渲染类
class Sphere {
public:
    Sphere(
        float radius,
        unsigned int sectorCount,
        unsigned int stackCount,
        const std::string& texturePath);

    ~Sphere();
    void Draw(Shader& shader, const glm::mat4& model);

private:
    void setupSphere(const std::string& texturePath);

private:
    unsigned int sphereVAO, sphereVBO, sphereEBO;
    unsigned int sphereTextureID;

    float radius;
    unsigned int sectorCount, stackCount;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};
