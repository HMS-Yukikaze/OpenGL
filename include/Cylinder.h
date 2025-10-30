#pragma once
#include "Object.h"
#include "Shader.h"
#include "Texture.h" 
#include <vector>

/**
 * @brief 圆柱体对象类，继承自Object，包含顶点生成逻辑。
 */
class CylinderObject : public Object {
public:
    CylinderObject(std::shared_ptr<Shader> shader, const std::string& texturePath);
    ~CylinderObject() override = default;

    void init() override;
    void draw(const glm::mat4& view, const glm::mat4& projection) override;

private:
    std::unique_ptr<GLMesh> mesh_;  // VAO/VBO/EBO 管理
    std::unique_ptr<Texture> texture_; // 贴图
    int vertexCount_ = 0;           // 用于 glDrawArrays 的顶点数量
};
