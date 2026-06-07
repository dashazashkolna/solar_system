//
// Created by daria on 07.06.26.
//

#ifndef SOLAR_SYSTEM_SKYBOX_H
#define SOLAR_SYSTEM_SKYBOX_H



#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Shader.h"
#include "Texture.h"

class Skybox {
public:
    Skybox(Texture* texture, Shader* shader);
    ~Skybox();
    void draw(const glm::mat4& projection, const glm::mat4& view);

private:
    unsigned int VAO, VBO;
    Texture* starTexture;
    Shader* skyboxShader;
    void setupQuad();
};



#endif //SOLAR_SYSTEM_SKYBOX_H
