//
// Created by daria on 03.06.26.
//

#ifndef SOLAR_SYSTEM_MESH_H
#define SOLAR_SYSTEM_MESH_H



#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    void Draw();

private:
    unsigned int VAO, VBO, EBO;
    void setupMesh();
};


#endif //SOLAR_SYSTEM_MESH_H
