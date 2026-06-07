//
// Created by daria on 04.06.26.
//

#ifndef SOLAR_SYSTEM_SOLARSYSTEM_H
#define SOLAR_SYSTEM_SOLARSYSTEM_H


#pragma once
#include <vector>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Model.h"
#include "Texture.h"
#include "Shader.h"
#include "Material.h"

struct Planet {
    std::unique_ptr<Model> model;
    std::unique_ptr<Texture> texture;
    Material material;

    // Орбітальні параметри
    float orbitRadius;
    float orbitSpeed;
    float currentAngle;

    // Власні параметри
    glm::vec3 color;
    glm::vec3 scale;
    float rotationSpeed;
    float currentRotation;

    bool hasTexture;

    std::unique_ptr<Model> ringModel;
    std::unique_ptr<Texture> ringTexture;
    bool hasRing;
};

class SolarSystem {
public:
    SolarSystem(Shader& planetShader, Shader& sunShader);
    void update(float deltaTime);
    void draw(const glm::mat4& projection, const glm::mat4& view, const glm::vec3& viewPos);
    glm::vec3 getEarthPosition() const;

private:
    Shader& planetShader;
    Shader& sunShader;

    // Параметри для передачі в шейдер
    glm::mat4 projection;
    glm::mat4 view;
    glm::vec3 viewPos;
    glm::vec3 lightPos;
    glm::vec3 lightColor;
    glm::vec3 ambientLight;
    float lightConstant, lightLinear, lightQuadratic;

    std::vector<Planet> planets;

    void drawPlanet(Planet& planet);
    void setupSun();
    void setupPlanets();
};



#endif //SOLAR_SYSTEM_SOLARSYSTEM_H
