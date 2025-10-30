## include 目录（头文件）
| 文件           | 作用                                     |
| ------------ | -------------------------------------- |
| `Camera.h`   | 定义相机类，实现视角控制、视图矩阵生成                    |
| `Object.h`   | 抽象基类，所有可渲染对象（Cube/Sphere/Cylinder）都继承它 |
| `Cube.h`     | Cube 类声明，继承 Object                     |
| `Sphere.h`   | Sphere 类声明，继承 Object                   |
| `Cylinder.h` | Cylinder 类声明，继承 Object                 |
| `Terrain.h`  | 地形类声明，用于渲染沙地                           |
| `Shader.h`   | Shader 类声明，封装 OpenGL 着色器加载、编译、使用       |
| `glad/`      | OpenGL 函数加载器头文件（gl.h、glad.h）           |
##  src 目录（源文件）
| 文件             | 作用                                      |
| -------------- | --------------------------------------- |
| `Camera.cpp`   | Camera 类实现                              |
| `Shader.cpp`   | Shader 类实现，包括 shader 编译、链接、设置 uniform 等 |
| `Cube.cpp`     | Cube 类实现，包括 VAO/VBO 初始化、draw()          |
| `Sphere.cpp`   | Sphere 类实现，同上                           |
| `Cylinder.cpp` | Cylinder 类实现，同上                         |
| `Terrain.cpp`  | 地形类实现，生成地形网格并渲染                         |
