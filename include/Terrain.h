#ifndef TERRAIN_H
#define TERRAIN_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <cmath>

class Terrain {
public:
    // 网格数据
    unsigned int VAO, VBO, EBO;
    GLsizei indexCount;

    /**
     * @brief 构造函数，生成地形网格并创建 OpenGL 缓冲区
     * @param rows 网格行数
     * @param cols 网格列数
     * @param scale 地形函数缩放因子
     * @param spacing 网格顶点间距
     */
    Terrain(int rows, int cols, float scale, float spacing);
    
    // 析构函数，清理 GL 资源
    ~Terrain();

    // 渲染网格
    void Draw() const;

private:
    // 地形高度生成函数
    float duneHeight(float x, float z) const;
    
    // 网格构建函数
    void buildTerrain(int rows, int cols, float scale, float spacing);
};

#endif
