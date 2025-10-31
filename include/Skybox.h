#ifndef SKYBOX_H
#define SKYBOX_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>
#include "stb_image.h"
#include "Shader.h"

class Skybox
{
public:
    Skybox(std::shared_ptr<Shader> shader,const std::vector<std::string>& faces);
    void Draw(const glm::mat4& view, const glm::mat4& projection);
    ~Skybox();

private:
    unsigned int cubemapTexture;
    unsigned int skyboxVAO, skyboxVBO;
    std::shared_ptr<Shader> shader;

    unsigned int loadCubemap(const std::vector<std::string>& faces);
};

#endif // SKYBOX_H
