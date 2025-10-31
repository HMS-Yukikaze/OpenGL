# 3D 场景搭建
- 渲染一个 3D 场景（如房间、简单地形、太阳系等）。

- 至少包含 3 种不同的几何体（立方体、球体、圆柱等）。

## 光照与材质

- 实现 Phong 光照模型（环境光 + 漫反射 + 镜面反射）。

- 至少 2 个点光源/平行光，可调整颜色和强度。

## 纹理映射

- 为物体应用 纹理贴图（如木箱、砖墙、天空盒等）。

## 相机控制

- 实现 第一人称/第三人称相机（WASD 移动 + 鼠标旋转视角）。


## include 目录（头文件）
| 文件           | 作用                                     |
| ------------ | -------------------------------------- |
| `glad/`      | OpenGL 函数加载器头文件（gl.h、glad.h）           | 
| `Camera.h`   | 定义相机类，实现视角控制、视图矩阵生成                    | 
| `ConfigLoader.h`   | 配置文件读取类                   | 
| `Mesh.h`     |         | 
| `Model.h` |             |
| `Shader.h`   | Shader 类声明，封装 OpenGL 着色器加载、编译、使用       |
| `json.hpp`   |  nlohmann/json   |
| `Cube.h`     | Cube 类声明                     |
| `Sphere.h`   | Sphere 类声明                   | 
| `Cylinder.h` | Cylinder 类声明                 | 
| `Terrain.h`  | 地形类声明，用于渲染沙地                           |


##  src 目录（源文件）
| 文件             | 作用                                      |
| -------------- | --------------------------------------- |
| `Camera.cpp`   | Camera 类实现                              |
| `Cube.cpp`     | Cube 类实现，包括 VAO/VBO 初始化、draw()          |
| `Sphere.cpp`   | Sphere 类实现，同上                           |
| `Cylinder.cpp` | Cylinder 类实现，同上                         |
| `Terrain.cpp`  | 地形类实现，生成地形网格并渲染                         |