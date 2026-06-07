//
// Created by daria on 04.06.26.
//

#include "SolarSystem.h"
#include "Config.h"
#include <iostream>
#include <cmath>
#include <GLFW/glfw3.h>

SolarSystem::SolarSystem(Shader& planetShader, Shader& sunShader)
    : planetShader(planetShader), sunShader(sunShader),
      ambientLight(0.4f, 0.35f, 0.3f),
      lightConstant(1.0f), lightLinear(0.09f), lightQuadratic(0.032f) {

    lightPos = glm::vec3(0.0f, 0.0f, 0.0f);
    lightColor = glm::vec3(1.5f, 1.2f, 0.8f);

    projection = glm::mat4(1.0f);
    view = glm::mat4(1.0f);
    viewPos = glm::vec3(0.0f, 0.0f, 5.0f);

    setupSun();
    setupPlanets();
}

void SolarSystem::setupSun() {
    Planet sun;
    sun.model = std::make_unique<Model>(Config::Paths::SPHERE_MODEL);
    sun.texture = std::make_unique<Texture>(Config::Paths::SUN_TEXTURE.c_str());
    sun.hasTexture = true;
    sun.color = glm::vec3(1.0f, 0.8f, 0.4f);
    sun.scale = glm::vec3(2.0f);
    sun.orbitRadius = 0.0f;
    sun.orbitSpeed = 0.0f;
    sun.currentAngle = 0.0f;
    sun.rotationSpeed = 0.2f;
    sun.currentRotation = 0.0f;

    sun.material.ambient = glm::vec3(0.3f, 0.2f, 0.1f);
    sun.material.diffuse = glm::vec3(1.0f, 0.8f, 0.5f);
    sun.material.specular = glm::vec3(0.8f, 0.7f, 0.5f);
    sun.material.shininess = 128.0f;

    planets.push_back(std::move(sun));
}

void SolarSystem::setupPlanets() {
    // Юпітер
    Planet jupiter;
    jupiter.model = std::make_unique<Model>(Config::Paths::SPHERE_MODEL);
    jupiter.texture = std::make_unique<Texture>(Config::Paths::JUPITER_TEXTURE.c_str());
    jupiter.hasTexture = true;
    jupiter.color = glm::vec3(0.8f, 0.6f, 0.3f);
    jupiter.scale = glm::vec3(1.0f);
    jupiter.orbitRadius = 6.05f;
    jupiter.orbitSpeed = 25.0f;
    jupiter.currentAngle = 0.0f;
    jupiter.rotationSpeed = 50.0f;
    jupiter.currentRotation = 0.0f;

    jupiter.material.ambient = glm::vec3(0.2f, 0.15f, 0.1f);
    jupiter.material.diffuse = glm::vec3(0.8f, 0.6f, 0.3f);
    jupiter.material.specular = glm::vec3(0.6f, 0.5f, 0.4f);
    jupiter.material.shininess = 32.0f;

    planets.push_back(std::move(jupiter));

    // Сатурн
    Planet saturn;
    saturn.model = std::make_unique<Model>(Config::Paths::SPHERE_MODEL);
    saturn.texture = std::make_unique<Texture>(Config::Paths::SATURN_TEXTURE.c_str());
    saturn.hasTexture = true;
    saturn.color = glm::vec3(0.9f, 0.7f, 0.4f);
    saturn.scale = glm::vec3(0.8f);
    saturn.orbitRadius = 9.5f;
    saturn.orbitSpeed = 10.0f;
    saturn.currentAngle = 120.0f;
    saturn.rotationSpeed = 40.0f;
    saturn.currentRotation = 0.0f;

    saturn.material.ambient = glm::vec3(0.2f, 0.15f, 0.1f);
    saturn.material.diffuse = glm::vec3(0.7f, 0.5f, 0.3f);
    saturn.material.specular = glm::vec3(0.5f, 0.4f, 0.3f);
    saturn.material.shininess = 28.0f;

    saturn.hasRing = true;
    saturn.ringModel = std::make_unique<Model>(Config::Paths::RING_MODEL);
    saturn.ringTexture = std::make_unique<Texture>(Config::Paths::RING_TEXTURE.c_str());

    planets.push_back(std::move(saturn));

    // Марс
    Planet mars;
    mars.model = std::make_unique<Model>(Config::Paths::SPHERE_MODEL);
    mars.texture = std::make_unique<Texture>(Config::Paths::MARS_TEXTURE.c_str());
    mars.hasTexture = true;
    mars.color = glm::vec3(0.9f, 0.3f, 0.2f);
    mars.scale = glm::vec3(0.4f);
    mars.orbitRadius = 4.4f;
    mars.orbitSpeed = 45.0f;
    mars.currentAngle = 180.0f;
    mars.rotationSpeed = 60.0f;
    mars.currentRotation = 0.0f;

    mars.material.ambient = glm::vec3(0.15f, 0.05f, 0.05f);
    mars.material.diffuse = glm::vec3(0.9f, 0.3f, 0.2f);
    mars.material.specular = glm::vec3(0.4f, 0.2f, 0.1f);
    mars.material.shininess = 25.0f;

    planets.push_back(std::move(mars));

    // Земля
    Planet earth;
    earth.model = std::make_unique<Model>(Config::Paths::SPHERE_MODEL);
    earth.texture = std::make_unique<Texture>(Config::Paths::EARTH_TEXTURE.c_str());
    earth.hasTexture = true;
    earth.color = glm::vec3(0.2f, 0.5f, 0.8f);
    earth.scale = glm::vec3(0.6f);
    earth.orbitRadius = 3.0f;
    earth.orbitSpeed = 35.0f;
    earth.currentAngle = 60.0f;
    earth.rotationSpeed = 55.0f;
    earth.currentRotation = 0.0f;

    earth.material.ambient = glm::vec3(0.1f, 0.1f, 0.2f);
    earth.material.diffuse = glm::vec3(0.3f, 0.5f, 0.8f);
    earth.material.specular = glm::vec3(0.4f, 0.4f, 0.5f);
    earth.material.shininess = 30.0f;

    planets.push_back(std::move(earth));
}

void SolarSystem::update(float deltaTime) {
    for (auto& planet : planets) {
        // Оновлення орбітального кута
        planet.currentAngle += planet.orbitSpeed * deltaTime;
        if (planet.currentAngle > 360.0f)
            planet.currentAngle -= 360.0f;

        // Оновлення власного обертання
        planet.currentRotation += planet.rotationSpeed * deltaTime;
        if (planet.currentRotation > 360.0f)
            planet.currentRotation -= 360.0f;
    }
}

void SolarSystem::drawPlanet(Planet& planet) {
    glm::mat4 model = glm::mat4(1.0f);

    // Вибір шейдера в залежності від того, це Сонце чи планета
    if (planet.orbitRadius == 0.0f) {
        // ========== СОНЦЕ ==========
        sunShader.use();

        // Сонце завжди в центрі
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(planet.currentRotation), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, planet.scale);

        sunShader.setMat4("model", model);
        sunShader.setMat4("view", view);
        sunShader.setMat4("projection", projection);
        sunShader.setFloat("time", glfwGetTime());

        if (planet.hasTexture && planet.texture) {
            planet.texture->bind(0);
            sunShader.setInt("texture_diffuse", 0);
        }

        planet.model->Draw();

    } else {
        // ========== ПЛАНЕТИ ==========
        planetShader.use();

        // Обчислення позиції на орбіті
        float radAngle = glm::radians(planet.currentAngle);
        float x = planet.orbitRadius * cos(radAngle);
        float z = planet.orbitRadius * sin(radAngle);
        model = glm::translate(model, glm::vec3(x, 0.0f, z));
        model = glm::rotate(model, glm::radians(planet.currentRotation), glm::vec3(0.0f, 1.0f, 0.0f));

        if (planet.hasRing && planet.ringModel) {
            glm::mat4 ringModel = model;  // копіюємо матрицю планети

            float ringScale = 0.3f;
            ringModel = glm::scale(ringModel, glm::vec3(ringScale, ringScale, ringScale));

            ringModel = glm::rotate(ringModel, glm::radians(45.0f), glm::vec3(1.0f, 0.0f, 0.0f));

            planetShader.setMat4("model", ringModel);
            planetShader.setMat3("normalMatrix", glm::transpose(glm::inverse(glm::mat3(ringModel))));

            if (planet.ringTexture) {
                planet.ringTexture->bind(0);
                planetShader.setInt("material.useTexture", 1);
            } else {
                planetShader.setInt("material.useTexture", 0);
                planetShader.setVec3("material.color", glm::vec3(0.8f, 0.7f, 0.5f));
            }

            planet.ringModel->Draw();
        }

        model = glm::scale(model, planet.scale);

        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

        planetShader.setMat4("model", model);
        planetShader.setMat4("view", view);
        planetShader.setMat4("projection", projection);
        planetShader.setMat3("normalMatrix", normalMatrix);
        planetShader.setVec3("viewPos", viewPos);

        planetShader.setVec3("lightPos", lightPos);
        planetShader.setVec3("lightColor", lightColor);
        planetShader.setFloat("lightConstant", lightConstant);
        planetShader.setFloat("lightLinear", lightLinear);
        planetShader.setFloat("lightQuadratic", lightQuadratic);
        planetShader.setVec3("ambientLight", ambientLight);

        if (planet.hasTexture && planet.texture) {
            planet.texture->bind(0);
            planetShader.setInt("material.useTexture", 1);
        } else {
            planetShader.setInt("material.useTexture", 0);
            planetShader.setVec3("material.color", planet.color);
        }

        planetShader.setVec3("material.ambient", planet.material.ambient);
        planetShader.setVec3("material.diffuse", planet.material.diffuse);
        planetShader.setVec3("material.specular", planet.material.specular);
        planetShader.setFloat("material.shininess", planet.material.shininess);

        planet.model->Draw();
    }
}

void SolarSystem::draw(const glm::mat4& proj, const glm::mat4& v, const glm::vec3& vPos) {
    projection = proj;
    view = v;
    viewPos = vPos;

    for (auto& planet : planets) {
        drawPlanet(planet);
    }
}

glm::vec3 SolarSystem::getEarthPosition() const {
    for (const auto& planet : planets) {
        if (planet.orbitRadius == 3.0f) {
            float radAngle = glm::radians(planet.currentAngle);
            float x = planet.orbitRadius * cos(radAngle);
            float z = planet.orbitRadius * sin(radAngle);
            return glm::vec3(x, 0.0f, z);
        }
    }
    return glm::vec3(0.0f, 0.0f, 0.0f);
}
