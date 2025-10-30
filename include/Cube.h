#pragma once
#include "Object.h"
#include "Shader.h"
#include "Texture.h" 


class CubeObject : public Object {
public:
    CubeObject(std::shared_ptr<Shader> shader,const std::string& texturePath);
    ~CubeObject() override = default;

    void init() override;
    void draw(const glm::mat4& view, const glm::mat4& projection) override;

private:
    std::unique_ptr<GLMesh> mesh_;  // RAII管理VAO/VBO
    std::unique_ptr<Texture> texture_;//贴图
};

