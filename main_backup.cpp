// src/main.cpp
#include <GLFW/glfw3.h>
#include <glad/gl.h>


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>


// --- settings ---
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

// simple camera
glm::vec3 camPos = glm::vec3(0.0f, 20.0f, 40.0f);
glm::vec3 camFront = glm::vec3(0.0f, -0.25f, -1.0f);
glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
float yaw = -90.0f;
float pitch = -15.0f;
bool firstMouse = true;
float fov = 45.0f;

bool keys[1024];

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// shader helper
GLuint compileShader(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, nullptr);
  glCompileShader(s);
  int ok;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char buf[1024];
    glGetShaderInfoLog(s, 1024, nullptr, buf);
    std::cerr << "Shader compile error: " << buf << std::endl;
  }
  return s;
}
GLuint linkProgram(GLuint vs, GLuint fs) {
  GLuint p = glCreateProgram();
  glAttachShader(p, vs);
  glAttachShader(p, fs);
  glLinkProgram(p);
  int ok;
  glGetProgramiv(p, GL_LINK_STATUS, &ok);
  if (!ok) {
    char buf[1024];
    glGetProgramInfoLog(p, 1024, nullptr, buf);
    std::cerr << "Program link error: " << buf << std::endl;
  }
  return p;
}

// --- shaders (embedded) ---
const char *vertexShaderSrc = R"GLSL(
#version 430 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTex;

out vec3 FragPos;
out vec3 Normal;
out float Height;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    Height = aPos.y;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)GLSL";

const char *fragmentShaderSrc = R"GLSL(
#version 430 core
in vec3 FragPos;
in vec3 Normal;
in float Height;

out vec4 FragColor;

uniform vec3 lightDir; // normalized
uniform vec3 viewPos;

void main(){
    // base sand color gradient by height
    vec3 low = vec3(0.93, 0.82, 0.60);  // pale sand
    vec3 high= vec3(0.87, 0.72, 0.45);  // darker sand on crests
    float h = clamp((Height + 5.0) / 10.0, 0.0, 1.0);
    vec3 baseColor = mix(low, high, h);

    // simple lambert
    vec3 N = normalize(Normal);
    vec3 L = normalize(-lightDir);
    float diff = max(dot(N, L), 0.0);

    // ambient + diffuse
    vec3 ambient = 0.25 * baseColor;
    vec3 diffuse = 1.0 * diff * baseColor;

    // rim / spec small
    vec3 V = normalize(viewPos - FragPos);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N,H), 0.0), 24.0) * 0.1;

    vec3 color = ambient + diffuse + vec3(spec);
    FragColor = vec4(color, 1.0);
}
)GLSL";

// generate a height for (x,z) — dune-like function
float duneHeight(float x, float z) {
  // combine some sin waves and a decaying noise-like function
  float h = 0.0f;
  h += 2.0f * sinf(0.12f * x + 0.1f * z);
  h += 1.2f * sinf(0.2f * z + 0.05f * x);
  h += 0.8f * sinf(0.15f * x - 0.08f * z);
  // small ripples
  h += 0.3f * sinf(0.8f * x) * cosf(0.7f * z);
  return h;
}

// build grid mesh
struct Mesh {
  GLuint VAO = 0, VBO = 0, EBO = 0;
  GLsizei indexCount = 0;
};
Mesh buildTerrain(int rows, int cols, float scale, float spacing) {
  // rows x cols vertices
  std::vector<float> verts;
  std::vector<unsigned int> idx;

  verts.reserve(rows * cols * 8); // pos(3) + normal(3) + uv(2)

  // positions
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      float x = (j - cols / 2) * spacing;
      float z = (i - rows / 2) * spacing;
      float y = duneHeight(x * scale, z * scale);
      // Placeholder normal, compute after indices
      verts.push_back(x);
      verts.push_back(y);
      verts.push_back(z);
      verts.push_back(0.0f);
      verts.push_back(1.0f);
      verts.push_back(0.0f); // normal
      verts.push_back((float)j / (cols - 1));
      verts.push_back((float)i / (rows - 1));
    }
  }

  // indices (triangle strip / indexed triangles)
  for (int i = 0; i < rows - 1; i++) {
    for (int j = 0; j < cols - 1; j++) {
      int v0 = i * cols + j;
      int v1 = v0 + 1;
      int v2 = v0 + cols;
      int v3 = v2 + 1;
      // two triangles v0,v2,v1 and v1,v2,v3
      idx.push_back(v0);
      idx.push_back(v2);
      idx.push_back(v1);
      idx.push_back(v1);
      idx.push_back(v2);
      idx.push_back(v3);
    }
  }

  // compute normals per triangle -> accumulate to vertices
  std::vector<glm::vec3> normals(rows * cols, glm::vec3(0.0f));
  for (size_t t = 0; t < idx.size(); t += 3) {
    unsigned int a = idx[t + 0], b = idx[t + 1], c = idx[t + 2];
    glm::vec3 A(verts[a * 8 + 0], verts[a * 8 + 1], verts[a * 8 + 2]);
    glm::vec3 B(verts[b * 8 + 0], verts[b * 8 + 1], verts[b * 8 + 2]);
    glm::vec3 C(verts[c * 8 + 0], verts[c * 8 + 1], verts[c * 8 + 2]);
    glm::vec3 N = glm::normalize(glm::cross(B - A, C - A));
    normals[a] += N;
    normals[b] += N;
    normals[c] += N;
  }
  for (size_t v = 0; v < normals.size(); ++v) {
    glm::vec3 n = glm::normalize(normals[v]);
    // write back to verts
    verts[v * 8 + 3] = n.x;
    verts[v * 8 + 4] = n.y;
    verts[v * 8 + 5] = n.z;
  }

  // create GL buffers
  Mesh mesh;
  glGenVertexArrays(1, &mesh.VAO);
  glGenBuffers(1, &mesh.VBO);
  glGenBuffers(1, &mesh.EBO);

  glBindVertexArray(mesh.VAO);
  glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
  glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(),
               GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * sizeof(unsigned int),
               idx.data(), GL_STATIC_DRAW);

  // layout
  // pos (0)
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8,
                        (void *)(0));
  // normal (1)
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8,
                        (void *)(sizeof(float) * 3));
  // uv (2)
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8,
                        (void *)(sizeof(float) * 6));

  glBindVertexArray(0);

  mesh.indexCount = (GLsizei)idx.size();
  return mesh;
}

// input callbacks
void key_callback(GLFWwindow *window, int key, int scancode, int action,
                  int mods) {
  if (action == GLFW_PRESS)
    keys[key] = true;
  if (action == GLFW_RELEASE)
    keys[key] = false;
  if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE)
    glfwSetWindowShouldClose(window, true);
}
void mouse_callback(GLFWwindow *window, double xpos, double ypos) {
  if (firstMouse) {
    lastX = (float)xpos;
    lastY = (float)ypos;
    firstMouse = false;
  }
  float xoffset = (float)xpos - lastX;
  float yoffset = lastY - (float)ypos;
  lastX = (float)xpos;
  lastY = (float)ypos;
  float sensitivity = 0.1f;
  xoffset *= sensitivity;
  yoffset *= sensitivity;
  yaw += xoffset;
  pitch += yoffset;
  if (pitch > 89.0f)
    pitch = 89.0f;
  if (pitch < -89.0f)
    pitch = -89.0f;
  glm::vec3 front;
  front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
  front.y = sin(glm::radians(pitch));
  front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
  camFront = glm::normalize(front);
}
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
  fov -= (float)yoffset;
  if (fov < 10.0f)
    fov = 10.0f;
  if (fov > 90.0f)
    fov = 90.0f;
}

int main() {
  if (!glfwInit())
    return -1;
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#if defined(__APPLE__)
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
                                        "Simple Desert Terrain", NULL, NULL);
  if (!window) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  // callbacks and input
  glfwSetKeyCallback(window, key_callback);
  glfwSetCursorPosCallback(window, mouse_callback);
  glfwSetScrollCallback(window, scroll_callback);
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  if (!gladLoadGL(glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD\n";
    return -1;
  }
  std::cout << "GL Version: " << glGetString(GL_VERSION) << std::endl;

  glEnable(GL_DEPTH_TEST);

  // compile shaders
  GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSrc);
  GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSrc);
  GLuint program = linkProgram(vs, fs);
  glDeleteShader(vs);
  glDeleteShader(fs);

  // build terrain
  int rows = 200;
  int cols = 200;
  Mesh terrain = buildTerrain(rows, cols, 0.08f, 0.6f);

  // uniforms
  glm::vec3 lightDir = glm::normalize(glm::vec3(0.3f, -1.0f, 0.2f));

  // render loop
  while (!glfwWindowShouldClose(window)) {
    float currentFrame = (float)glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    // simple camera movement
    float speed = 10.0f * deltaTime;
    if (keys[GLFW_KEY_W])
      camPos += speed * camFront;
    if (keys[GLFW_KEY_S])
      camPos -= speed * camFront;
    if (keys[GLFW_KEY_A])
      camPos -= glm::normalize(glm::cross(camFront, camUp)) * speed;
    if (keys[GLFW_KEY_D])
      camPos += glm::normalize(glm::cross(camFront, camUp)) * speed;

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    glClearColor(0.8f, 0.9f, 1.0f, 1.0f); // sky color
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::lookAt(camPos, camPos + camFront, camUp);
    glm::mat4 projection = glm::perspective(
        glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 500.0f);

    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "model"), 1, GL_FALSE,
                       glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(program, "view"), 1, GL_FALSE,
                       glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(program, "projection"), 1, GL_FALSE,
                       glm::value_ptr(projection));
    glUniform3fv(glGetUniformLocation(program, "lightDir"), 1,
                 glm::value_ptr(lightDir));
    glUniform3fv(glGetUniformLocation(program, "viewPos"), 1,
                 glm::value_ptr(camPos));

    glBindVertexArray(terrain.VAO);
    glDrawElements(GL_TRIANGLES, terrain.indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // cleanup
  glDeleteVertexArrays(1, &terrain.VAO);
  glDeleteBuffers(1, &terrain.VBO);
  glDeleteBuffers(1, &terrain.EBO);
  glDeleteProgram(program);

  glfwTerminate();
  return 0;
}
