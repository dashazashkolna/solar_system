//
// Created by daria on 04.06.26.
//

#include "SolarSystem.h"
#include "Config.h"
#include <iostream>


SolarSystem::SolarSystem(Shader& shader) : shader(shader) {
    loadPlanets();
}

void SolarSystem::loadPlanets() {
    setupJupiter();
}

void SolarSystem::setupJupiter() {
    Planet jupiter;
    jupiter.model = new Model(Config::Paths::JUPITER_MODEL);
    jupiter.texture = new Texture(Config::Paths::JUPITER_TEXTURE.c_str());
    jupiter.position = Config::Jupiter::POSITION;
    jupiter.scale = Config::Jupiter::SCALE;
    jupiter.rotationSpeed = Config::Jupiter::ROTATION_SPEED;
    jupiter.currentRotation = 0.0f;
    jupiter.orbitRadius = 0.0f;
    jupiter.orbitSpeed = 0.0f;
    jupiter.currentOrbitAngle = 0.0f;

    jupiter.material.ambient = glm::vec3(0.2f, 0.15f, 0.1f);
    jupiter.material.diffuse = glm::vec3(0.8f, 0.6f, 0.3f);
    jupiter.material.specular = glm::vec3(0.6f, 0.5f, 0.4f);
    jupiter.material.shininess = 32.0f;

    planets.push_back(jupiter);
}

void SolarSystem::update(float deltaTime) {
    for (auto& planet : planets) {
        planet.currentRotation += planet.rotationSpeed * deltaTime;
        if (planet.currentRotation > 360.0f)
            planet.currentRotation -= 360.0f;

        planet.currentOrbitAngle += planet.orbitSpeed * deltaTime;
        if (planet.currentOrbitAngle > 360.0f)
            planet.currentOrbitAngle -= 360.0f;
    }
}

void SolarSystem::drawPlanet(Planet& planet) {
    glm::mat4 model = glm::mat4(1.0f);

    // Орбітальний рух
    float x = planet.orbitRadius * cos(glm::radians(planet.currentOrbitAngle));
    float z = planet.orbitRadius * sin(glm::radians(planet.currentOrbitAngle));
    glm::vec3 orbitPos = planet.position + glm::vec3(x, 0.0f, z);

    model = glm::translate(model, orbitPos);
    model = glm::rotate(model, glm::radians(planet.currentRotation), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, planet.scale);

    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

    shader.setMat4("model", model);
    shader.setMat3("normalMatrix", normalMatrix);

    // Текстура
    planet.texture->bind(0);
    shader.setInt("material.texture_diffuse", 0);

    // Матеріал
    shader.setVec3("material.ambient", planet.material.ambient);
    shader.setVec3("material.diffuse", planet.material.diffuse);
    shader.setVec3("material.specular", planet.material.specular);
    shader.setFloat("material.shininess", planet.material.shininess);

    planet.model->Draw();
}

void SolarSystem::draw() {
    for (auto& planet : planets) {
        drawPlanet(planet);
    }
}

void SolarSystem::setShaderUniforms(const glm::mat4& projection, const glm::mat4& view, const glm::vec3& viewPos) {
    shader.use();
    shader.setMat4("projection", projection);
    shader.setMat4("view", view);
    shader.setVec3("viewPos", viewPos);
}