#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>
#include <sstream>
#include <filesystem>
#include "../include/ConfigLoader.h"
#include "../include/Model.h"
#include "../include/Camera.h"
#include "../include/Cube.h"
#include "../include/Sphere.h"
#include "../include/Skybox.h"
#include "../include/Cylinder.h"

// 屏幕设置
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 900;

// 摄像机
Camera camera(glm::vec3(0.0f, 5.0f, 10.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
// 时间
float deltaTime = 0.0f; // 当前帧与上一帧的时间差
float lastFrame = 0.0f; // 上一帧的时间

// 光源设置
glm::vec3 lightPos(5.0f, 10.0f, 5.0f);
glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

bool keys[1024]; // 用于键盘状态

// 函数声明
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

/**
 * @brief 初始化GLFW、窗口和GLAD
 * @param window GLFW窗口指针的引用
 * @return 是否初始化成功
 */
bool initialize(GLFWwindow*& window);

int main()
{
    Config cfg = loadConfig("config.json");
    GLFWwindow* window = nullptr;
    if (!initialize(window)) {
        return -1;
    }
    stbi_set_flip_vertically_on_load(true);
    // 启用深度测试
    if (cfg.depthTest)
        glEnable(GL_DEPTH_TEST);

    glClearColor(cfg.clearColor.r, cfg.clearColor.g, cfg.clearColor.b, cfg.clearColor.a);

    //------3d model-----
    Shader modelShader(cfg.vertexShader.c_str(), cfg.fragmentShader.c_str());
    Model sodaModel(cfg.modelPath);

    // 新的光照着色器 (用于 Sphere 和 Cylinder)
    Shader standardShader("shaders/lighting.vert", "shaders/lighting.frag");
    // 创建立方体着色器 (使用配置文件中独立路径)
    Shader cubeShader(cfg.cubeVertexShader.c_str(), cfg.cubeFragmentShader.c_str());
    Cube myCube(cfg.cubeTexturePath);
 
    // 创建一个带纹理的球体
    Shader spShader("shaders/Sphere.vs", "shaders/Sphere.fs");
    Sphere sphere(1.0f, 64, 64, "metal.png");
    Cylinder cylinder(0.3f,3.0f,72,"rosewood.png");

    std::vector<std::string> faces = {"res/dark-s_px.jpg", "res/dark-s_nx.jpg", "res/dark-s_py.jpg", "res/dark-s_ny.jpg", "res/dark-s_pz.jpg", "res/dark-s_nz.jpg"};
    auto skyboxShader = std::make_shared<Shader>("shaders/skybox.vs", "shaders/skybox.fs");
    Skybox skybox(skyboxShader, faces); // folder containing dark-s_*.jpg

    //------相机------------
    camera = Camera(cfg.cameraPos);
    camera.zoom = cfg.zoom;

    // 渲染循环
    while (!glfwWindowShouldClose(window)) {
        // 计算帧时间
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(window);
        //  渲染指令
        glClearColor(cfg.clearColor.r, cfg.clearColor.g, cfg.clearColor.b, cfg.clearColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(camera.zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 model = glm::mat4(1.0f);

// ================== 绘制 ==================
#if 1
        //=====外部模型 (Model)========
        modelShader.use();
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);

        // 设置模型光照Uniform (简化，只设置灯光位置和颜色)
        modelShader.setVec3("lightPos", lightPos);
        modelShader.setVec3("viewPos", camera.Position);
        modelShader.setVec3("lightColor", lightColor);

        model = glm::translate(model, cfg.modelTranslate);
        model = glm::rotate(model, glm::radians(cfg.modelRotate.x), glm::vec3(10.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(cfg.modelRotate.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(cfg.modelRotate.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, cfg.modelScale);

        modelShader.setMat4("model", model);
        // 模型光照还需要法线矩阵
        glm::mat3 modelNormalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
        modelShader.setMat3("normalMatrix", modelNormalMatrix);
        sodaModel.Draw(modelShader);
#endif
        spShader.use();
        glm::mat4 spmodel = glm::mat4(1.0f);
        spmodel = glm::translate(spmodel, glm::vec3(-3.0f, 1.5f, 0.0f));
        spmodel = glm::rotate(spmodel, (float)glfwGetTime(), glm::vec3(-10.0f, 0.0f, 0.0f));
        spShader.setMat4("projection", projection);
        spShader.setMat4("model", spmodel);
        spShader.setMat4("view", view);
        sphere.Draw(spShader, spmodel);
       
        //==================
        spShader.use();
        glm::mat4 clmodel = glm::mat4(1.0f);
        clmodel = glm::translate(clmodel, glm::vec3(-3.0f, -3.0f, 0.0f));
        //clmodel = glm::rotate(clmodel, (float)glfwGetTime(), glm::vec3(-10.0f, 0.0f, 0.0f));
        spShader.setMat4("projection", projection);
        spShader.setMat4("model", clmodel);
        spShader.setMat4("view", view);
        cylinder.Draw(spShader,clmodel);
        // ================== 绘制立方体 (Cube) ==================
        cubeShader.use();
        cubeShader.setMat4("projection", projection);
        cubeShader.setMat4("view", view);

        glm::mat4 cubeModel = glm::mat4(1.0f);
        // 将立方体放置在 (-5, 2, 0) 位置，略微放大，并使其绕Y轴旋转
        cubeModel = glm::translate(cubeModel, glm::vec3(5.0f, 2.0f, 0.0f));
        cubeModel = glm::rotate(cubeModel, (float)glfwGetTime() * 0.5f, glm::vec3(0.0f, 1.0f, 0.0f)); // 绕Y轴旋转
        cubeModel = glm::scale(cubeModel, glm::vec3(1.5f));

        // 调用 Cube 的 Draw 方法，它会在内部设置 Model 矩阵和绑定纹理
        standardShader.use();
        myCube.Draw(cubeShader, cubeModel);
        
        //----sky
        skybox.Draw(view, projection);

        // 检查并调用事件，交换缓冲
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
// ======================= 函数实现 =======================

bool initialize(GLFWwindow*& window)
{
    // 初始化 GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口对象
    window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Starry Sky", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(window);

    // 注册回调函数
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // 告诉 GLFW 捕获鼠标
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // 初始化 GLAD
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    return true;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // WASD 移动
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

// GLFW: 当窗口大小改变时（通过操作系统或用户），此回调函数将会执行
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// GLFW: 鼠标移动时调用此回调函数
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = (float)xposIn;
    float ypos = (float)yposIn;

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // 注意是反向的，因为 y 坐标是从底部往顶部递增的

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// GLFW: 鼠标滚轮滚动时调用此回调函数
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    // 滚轮控制 FOV，实现缩放效果   
    camera.ProcessMouseScroll((float)yoffset);
}
