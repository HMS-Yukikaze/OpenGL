#pragma once
#include <string>
#include <glad/gl.h> 

class Texture {
public:
    explicit Texture(const std::string& path, bool flipVertically = true);
    ~Texture();

    // 禁止拷贝，允许移动
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void bind(GLuint unit = 0) const;
    GLuint id() const { return textureID_; }

private:
    GLuint textureID_ = 0;
};
