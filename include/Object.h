#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include "Shader.h"

struct GLMesh {
    unsigned int VAO = 0;
    unsigned int VBO = 0;

    GLMesh() = default;
    ~GLMesh() {
        if (VBO) glDeleteBuffers(1, &VBO);
        if (VAO) glDeleteVertexArrays(1, &VAO);
    }
};



class Object {
public:
    Object(std::shared_ptr<Shader> shader);
    virtual ~Object() = default;

    // 通用属性
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f};
    glm::vec3 scale{1.0f};
    glm::vec3 color{1.0f};

    // 初始化资源（VAO/VBO等）
    virtual void init() = 0;

    // 更新逻辑（动画、旋转等）
    virtual void update(float deltaTime);

    // 绘制（由子类实现具体顶点数据）
    virtual void draw(const glm::mat4& view, const glm::mat4& projection) = 0;

protected:
    std::shared_ptr<Shader> shader_;  // 共享shader资源

    glm::mat4 modelMatrix() const;
};
