#include "../include/Terrain.h"
#include <glm/glm.hpp> 
#include <algorithm> // for glm::max

// -------------------------------------------------------------
// Helper function: Simple procedural height (Sand Dune approximation)
// -------------------------------------------------------------

/**
 * @brief 使用三角函数生成类似波浪起伏的沙丘高度。
 * * @param x World coordinate X 
 * @param z World coordinate Z
 * @return float Corresponding height Y value
 */
float Terrain::duneHeight(float x, float z) const {
    // x and z are scaled by the 'scale' factor in the constructor
    
    float height = 0.0f;
    
    // Main wave (smooth, long waves)
    height += 1.5f * sin(x * 0.5f) * cos(z * 0.5f);
    
    // Secondary waves (increase detail and randomness)
    height += 0.5f * sin(x * 1.5f + 10.0f) * cos(z * 1.5f + 5.0f);
    
    // High-frequency noise simulation
    height += 0.1f * sin(x * 5.0f) + 0.1f * cos(z * 7.0f);
    
    // Limit minimum height to 0, ensuring terrain doesn't go below Y=0 plane
    return glm::max(0.0f, height);
}


// -------------------------------------------------------------
// Core Implementation: buildTerrain
// -------------------------------------------------------------

/**
 * @brief Builds the vertex and index data for the terrain mesh and uploads it to the GPU.
 */
void Terrain::buildTerrain(int rows, int cols, float scale, float spacing) {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    // 1. Generate vertex data (Position + Texture Coords = 5 floats/vertex)
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Calculate normalized (u, v) coordinates, from 0.0 to 1.0
            float u_norm = (float)c / (cols - 1);
            float v_norm = (float)r / (rows - 1);

            // Map to world coordinates, center the grid at (0, 0)
            float x = (u_norm - 0.5f) * (cols - 1) * spacing;
            float z = (v_norm - 0.5f) * (rows - 1) * spacing;
            
            // Calculate height (Y)
            // Scale x and z before passing to the height function
            float y = duneHeight(x * scale, z * scale);
            
            // Position (x, y, z)
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // Texture Coords (u, v) - Tiling texture, using a large factor
            vertices.push_back(u_norm * 10.0f); 
            vertices.push_back(v_norm * 10.0f); 
        }
    }

    // 2. Generate index data (Indices)
    for (int r = 0; r < rows - 1; ++r) {
        for (int c = 0; c < cols - 1; ++c) {
            unsigned int p1 = r * cols + c;         // Bottom-Left
            unsigned int p2 = r * cols + c + 1;     // Bottom-Right
            unsigned int p3 = (r + 1) * cols + c;   // Top-Left
            unsigned int p4 = (r + 1) * cols + c + 1;// Top-Right

            // Form two triangles (one quad)
            // Triangle 1: p1, p3, p2 (Bottom-Left, Top-Left, Bottom-Right)
            indices.push_back(p1);
            indices.push_back(p3);
            indices.push_back(p2);

            // Triangle 2: p2, p3, p4 (Bottom-Right, Top-Left, Top-Right)
            indices.push_back(p2);
            indices.push_back(p3);
            indices.push_back(p4);
        }
    }
    
    this->indexCount = indices.size();

    // 3. Bind OpenGL buffers
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    
    // VBO: Vertex Data
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // EBO: Index Data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // Attribute Pointer (Position: location 0)
    // Stride: 5 floats per vertex (x, y, z, u, v)
    GLsizei stride = 5 * sizeof(float);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // Attribute Pointer (Texture Coords: location 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// -------------------------------------------------------------
// Constructor, Destructor, Draw
// -------------------------------------------------------------

Terrain::Terrain(int rows, int cols, float scale, float spacing)
    : VAO(0), VBO(0), EBO(0), indexCount(0) {
    
    std::cout << "Building Terrain: Rows=" << rows << ", Cols=" << cols << std::endl;
    // Ensure parameters are reasonable
    rows = glm::max(rows, 2);
    cols = glm::max(cols, 2);
    
    buildTerrain(rows, cols, scale, spacing);
}

Terrain::~Terrain() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
    if (EBO) glDeleteBuffers(1, &EBO);
}

/**
 * @brief Renders the terrain mesh.
 */
void Terrain::Draw() const {
    if (VAO == 0) return;
    
    glBindVertexArray(VAO);
    // Draw using EBO (indices)
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
