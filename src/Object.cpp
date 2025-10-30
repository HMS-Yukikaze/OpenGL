// Object.cpp
#include "../include/Object.h"

Object::Object(std::shared_ptr<Shader> shader)
    : shader_(std::move(shader)) {}

void Object::update(float /*deltaTime*/) {
    // 默认无动画逻辑，可以在子类中覆盖
}

glm::mat4 Object::modelMatrix() const {
    glm::mat4 model(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1, 0, 0));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0, 0, 1));
    model = glm::scale(model, scale);
    return model;
}
