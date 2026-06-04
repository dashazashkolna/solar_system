//
// Created by daria on 03.06.26.
//

#ifndef SOLAR_SYSTEM_POINTLIGHT_H
#define SOLAR_SYSTEM_POINTLIGHT_H



#pragma once
#include <glm/glm.hpp>

struct PointLight {
    glm::vec3 position;
    glm::vec3 color;
    float constant, linear, quadratic;

    PointLight(glm::vec3 pos = glm::vec3(0.0f), glm::vec3 col = glm::vec3(1.0f))
        : position(pos), color(col), constant(1.0f), linear(0.09f), quadratic(0.032f) {}
};



#endif //SOLAR_SYSTEM_POINTLIGHT_H
