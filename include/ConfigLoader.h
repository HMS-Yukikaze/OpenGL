#pragma once
#include <json.hpp>
#include <fstream>
#include <iostream>
#include <glm/glm.hpp>

struct Config {
    unsigned int width = 1200;
    unsigned int height = 900;
    std::string title = "3D Viewer";

    glm::vec3 cameraPos = glm::vec3(0.0f, 3.0f, 10.0f);
    float zoom = 45.0f;
    float movementSpeed = 2.5f;
    float mouseSensitivity = 0.1f;

    bool depthTest = true;
    glm::vec4 clearColor = glm::vec4(0.2f, 0.3f, 0.3f, 1.0f);

    std::string modelPath;
    glm::vec3 modelTranslate;
    glm::vec3 modelRotate;
    glm::vec3 modelScale;

    std::string vertexShader;
    std::string fragmentShader;
    //cube
    std::string cubeVertexShader;
    std::string cubeFragmentShader;
    std::string cubeTexturePath;
};

inline Config loadConfig(const std::string& path) {
    Config cfg;
    try {
        std::ifstream file(path);
        nlohmann::json j;
        file >> j;

        cfg.width = j["window"]["width"];
        cfg.height = j["window"]["height"];
        cfg.title = j["window"]["title"];

        auto cam = j["camera"];
        cfg.cameraPos = glm::vec3(cam["position"][0], cam["position"][1], cam["position"][2]);
        cfg.zoom = cam["fov"];
        cfg.movementSpeed = cam["movementSpeed"];
        cfg.mouseSensitivity = cam["mouseSensitivity"];

        auto render = j["render"];
        cfg.depthTest = render["enableDepthTest"];
        cfg.clearColor = glm::vec4(render["clearColor"][0], render["clearColor"][1],
                                   render["clearColor"][2], render["clearColor"][3]);

        auto mdl = j["model"];
        cfg.modelPath = mdl["path"];
        cfg.modelTranslate = glm::vec3(mdl["translate"][0], mdl["translate"][1], mdl["translate"][2]);
        cfg.modelRotate = glm::vec3(mdl["rotation"][0], mdl["rotation"][1], mdl["rotation"][2]);
        cfg.modelScale = glm::vec3(mdl["scale"][0], mdl["scale"][1], mdl["scale"][2]);

        auto shader = j["shader"];
        cfg.vertexShader = shader["vertex"];
        cfg.fragmentShader = shader["fragment"];

        auto cubeShader = j["cubeShader"];
        cfg.cubeVertexShader = shader["vertex"];
        cfg.cubeFragmentShader = shader["fragment"];

        auto textures=j["textures"];
        cfg.cubeTexturePath=textures["cube"];
    }
    catch (const std::exception& e) {
        std::cerr << "[ConfigLoader] Failed to parse config: " << e.what() << std::endl;
        throw std::runtime_error(e.what());
    }
    return cfg;
}
