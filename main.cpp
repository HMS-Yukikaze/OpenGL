#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>
#include <sstream>

#include "../include/Shader.h"
#include "../include/Camera.h"
#include "../include/Cube.h"
#include "../include/Sphere.h"
#include "../include/Cylinder.h"
#include "../include/Terrain.h"


// 屏幕设置
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 900;

glm::vec3 cameraPos   = glm::vec3(0.0f, 40.0f, 80.0f);
// 摄像机
Camera camera(glm::vec3(0.0f, 0.5f, 15.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
// 时间
float deltaTime = 0.0f;	// 当前帧与上一帧的时间差
float lastFrame = 0.0f; // 上一帧的时间

bool keys[1024]; // 用于键盘状态

// 函数声明
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);

/**
 * @brief 初始化GLFW、窗口和GLAD
 * @param window GLFW窗口指针的引用
 * @return 是否初始化成功
 */
bool initialize(GLFWwindow*& window);



int main() {
    GLFWwindow* window = nullptr;
    if (!initialize(window))
    {
        return -1;
    }

    // 启用深度测试
    glEnable(GL_DEPTH_TEST);
    // 编译着色器
    std::shared_ptr<Shader> sharedShader = std::make_shared<Shader>( "shaders/basic.vert","shaders/basic.frag");

    // 纹理路径（请确保这些文件存在于 assets/textures/ 目录下）
    const std::string CUBE_TEX = "res/Ano.png";
    const std::string SPHERE_TEX = "res/rosewood.png"; 
    const std::string CYLINDER_TEX = "res/metal.png"; 
    const std::string TERRAIN_TEX = "res/sandy_texture.png"; // 地形纹理
    
    // ================== 0. 地形设置 ==================
    // 创建地形对象 (200x200 网格, 0.1缩放, 0.5间距)
    std::unique_ptr<Terrain> terrain = std::make_unique<Terrain>(200, 200, 0.1f, 0.5f);
    std::unique_ptr<Texture> terrainTexture = std::make_unique<Texture>(TERRAIN_TEX);

    // 1. 创建立方体对象
    std::unique_ptr<CubeObject> cube = std::make_unique<CubeObject>(
        sharedShader, 
        CUBE_TEX
    );
    cube->init();
    cube->position = glm::vec3(0.0f, 1.0f, 0.0f);
    cube->scale = glm::vec3(1.0f);
    
    // 2. 创建球体对象
    std::unique_ptr<SphereObject> sphere = std::make_unique<SphereObject>(
        sharedShader, 
        SPHERE_TEX 
    );
    sphere->init();
    sphere->position = glm::vec3(-5.0f, 1.0f, 0.0f); // 放置在左侧
    sphere->scale = glm::vec3(1.0f); 
    
    // 3. 创建圆柱体对象
    std::unique_ptr<CylinderObject> cylinder = std::make_unique<CylinderObject>(
        sharedShader, 
        CYLINDER_TEX 
    );
    cylinder->init();
    cylinder->position = glm::vec3(5.0f, 1.0f, 0.0f); // 放置在右侧
    cylinder->scale = glm::vec3(1.0f); 
    
    //渲染循环
    while (!glfwWindowShouldClose(window)) {
        // 计算帧时间
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        //  渲染指令
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        float rotationSpeed = currentFrame * 10.0f;

        // //动态刷新
        // float time = static_cast<float>(glfwGetTime());
        // cube->rotation.y = time * 20.0f; // 每秒旋转20°
        // cube->update(0.016f); 
        // cube->draw(view, projection);
        
        // 旋转效果
        cube->rotation.y = rotationSpeed; 
        sphere->rotation.x = rotationSpeed * 0.5f; 
        cylinder->rotation.z = rotationSpeed;

        // 计算投影和视图矩阵
        glm::mat4 projection = glm::perspective(glm::radians(camera.Fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();

        // ================== 绘制地形 ==================
        sharedShader->use();
        // 地形位于世界原点，Model矩阵为单位矩阵
        sharedShader->setMat4("model", glm::mat4(1.0f)); 
        sharedShader->setMat4("view", view);
        sharedShader->setMat4("projection", projection);
        sharedShader->setVec3("color", glm::vec3(1.0f, 1.0f, 1.0f));
        
        glActiveTexture(GL_TEXTURE0);
        terrainTexture->bind();
        sharedShader->setInt("texture1", 0); 
        
        terrain->Draw();
        
        // 绘制立方体
        cube->update(0.016f); 
        cube->draw(view, projection);
        sphere->update(0.016f);
        sphere->draw(view, projection);
        cylinder->update(0.016f);
        cylinder->draw(view, projection);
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
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口对象
    window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Textured Cube (WASD + Scroll Zoom)", NULL, NULL);
    if (window == NULL)
    {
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
    // 注意：您需要在 src/gl_impl.cpp 中定义 GLAD_GL_IMPLEMENTATION
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }
    
    return true;
}


void processInput(GLFWwindow *window)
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

    if (firstMouse)
    {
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
