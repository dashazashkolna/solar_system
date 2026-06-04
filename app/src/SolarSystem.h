//
// Created by daria on 04.06.26.
//

#ifndef SOLAR_SYSTEM_SOLARSYSTEM_H
#define SOLAR_SYSTEM_SOLARSYSTEM_H



#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Model.h"
#include "Texture.h"
#include "Shader.h"
#include "Material.h"

struct Planet {
    Model* model;
    Texture* texture;
    Material material;
    glm::vec3 position;
    glm::vec3 scale;
    float rotationSpeed;
    float currentRotation;
    float orbitRadius;
    float orbitSpeed;
    float currentOrbitAngle;
};

class SolarSystem {
public:
    SolarSystem(Shader& shader);
    void loadPlanets();
    void update(float deltaTime);
    void draw();
    void setShaderUniforms(const glm::mat4& projection, const glm::mat4& view, const glm::vec3& viewPos);

private:
    Shader& shader;
    std::vector<Planet> planets;
    void setupJupiter();
    void drawPlanet(Planet& planet);
};



#endif //SOLAR_SYSTEM_SOLARSYSTEM_H
