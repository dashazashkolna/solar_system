#ifndef SOLAR_SYSTEM_METARIAL_H
#define SOLAR_SYSTEM_METARIAL_H



#pragma once
#include <glm/glm.hpp>

struct Material {
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;

    Material() : ambient(0.2f), diffuse(0.8f), specular(0.5f), shininess(32.0f) {}
};



#endif //SOLAR_SYSTEM_METARIAL_H
