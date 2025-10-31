#ifndef SHADER_H
#define SHADER_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
public:
    // 着色器程序 ID
    unsigned int ID;

    /**
     * @brief 构造函数，读取并构建着色器程序
     * @param vertexPath 顶点着色器文件路径
     * @param fragmentPath 片段着色器文件路径
     */
    Shader(const char* vertexPath, const char* fragmentPath);

    // 激活着色器
    void use() const;
    
    // Uniform 工具函数
    void setBool(const std::string &name, bool value) const;  
    void setInt(const std::string &name, int value) const;   
    void setFloat(const std::string &name, float value) const;
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;

private:
    // 编译着色器
    void compileShader(unsigned int shader, const std::string& source, const std::string& type);
    // 检查着色器编译或链接错误
    void checkCompileErrors(unsigned int shader, std::string type);
};



#endif
