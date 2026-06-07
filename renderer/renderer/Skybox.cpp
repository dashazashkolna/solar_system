//
// Created by daria on 07.06.26.
//

#include "Skybox.h"

#include <glm/gtc/matrix_transform.hpp>

static float quadVertices[] = {
    // позиції   // UV координати
    -1.0f,  1.0f,  0.0f, 1.0f,
    -1.0f, -1.0f,  0.0f, 0.0f,
     1.0f, -1.0f,  1.0f, 0.0f,

    -1.0f,  1.0f,  0.0f, 1.0f,
     1.0f, -1.0f,  1.0f, 0.0f,
     1.0f,  1.0f,  1.0f, 1.0f
};

Skybox::Skybox(Texture* texture, Shader* shader)
    : starTexture(texture), skyboxShader(shader) {
    setupQuad();
}

Skybox::~Skybox() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Skybox::setupQuad() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    // Позиції
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // UV координати
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Skybox::draw(const glm::mat4& projection, const glm::mat4& view) {
    glDisable(GL_DEPTH_TEST);

    skyboxShader->use();

    glm::mat4 viewNoTranslate = glm::mat4(glm::mat3(view));

    skyboxShader->setMat4("projection", projection);
    skyboxShader->setMat4("view", viewNoTranslate);

    starTexture->bind(0);
    skyboxShader->setInt("skyboxTexture", 0);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
}