#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <iostream>

// 定义可能的移动方向，用于键盘输入处理
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

// 默认值
const float YAW         = -90.0f;
const float PITCH       = -30.0f;
const float SPEED       = 5.0f;
const float SENSITIVITY = 0.1f;
const float FOV         = 45.0f;

class Camera {
public:
    // 摄像机属性
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

    // 欧拉角
    float Yaw;
    float Pitch;

    // 摄像机选项
    float MovementSpeed;
    float MouseSensitivity;
    float zoom;

    /**
     * @brief 构造函数
     * @param position 摄像机初始位置
     * @param up 世界坐标系上方向
     * @param yaw 初始偏航角
     * @param pitch 初始俯仰角
     */
    Camera(glm::vec3 position = glm::vec3(0.0f, 20.0f, 40.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH);

    // 获取视图矩阵
    glm::mat4 GetViewMatrix() const;

    /**
     * @brief 处理键盘输入
     * @param direction 移动方向
     * @param deltaTime 帧时间间隔
     */
    void ProcessKeyboard(Camera_Movement direction, float deltaTime);

    /**
     * @brief 处理鼠标移动
     * @param xoffset X轴偏移量
     * @param yoffset Y轴偏移量
     * @param constrainPitch 是否限制俯仰角
     */
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    
    /**
     * @brief 处理滚轮输入
     * @param yoffset 滚轮垂直偏移量
     */
    void ProcessMouseScroll(float yoffset);

private:
    // 计算前、右、上向量
    void updateCameraVectors();
};

#endif
