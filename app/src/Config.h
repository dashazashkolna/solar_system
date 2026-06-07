//
// Created by daria on 04.06.26.
//

#ifndef SOLAR_SYSTEM_CONFIG_H
#define SOLAR_SYSTEM_CONFIG_H

#pragma once
#include <string>
#include <glm/glm.hpp>

namespace Config {
    const unsigned int SCR_WIDTH = 800;
    const unsigned int SCR_HEIGHT = 600;
    const float CAMERA_SPEED = 2.5f;
    const float MOUSE_SENSITIVITY = 0.1f;

    namespace Paths {
        // Шейдери
        const std::string PLANET_VERT = "res/shaders/sphere.vert";
        const std::string PLANET_FRAG = "res/shaders/sphere.frag";
        const std::string SUN_VERT = "res/shaders/sun.vert";
        const std::string SUN_FRAG = "res/shaders/sun.frag";
        const std::string SKYBOX_VERT = "res/shaders/skybox.vert";
        const std::string SKYBOX_FRAG = "res/shaders/skybox.frag";

        // Моделі
        const std::string SPHERE_MODEL = "res/models/sphere.obj";
        const std::string RING_MODEL = "res/models/ring.obj";

        // Текстури
        const std::string SKYBOX_TEXTURE = "res/textures/stars.jpg";
        const std::string SUN_TEXTURE = "res/textures/sun.jpg";
        const std::string JUPITER_TEXTURE = "res/textures/jupiter.jpg";
        const std::string SATURN_TEXTURE = "res/textures/saturn.jpg";
        const std::string MARS_TEXTURE = "res/textures/mars.jpg";
        const std::string EARTH_TEXTURE = "res/textures/earth.jpg";
        const std::string RING_TEXTURE = "res/textures/ring.png";

    }

    namespace Lighting {
        const glm::vec3 LIGHT_POS(2.0f, 3.0f, 2.0f);
        const glm::vec3 LIGHT_COLOR(1.0f, 1.0f, 1.0f);
    }

    namespace Jupiter {
        const glm::vec3 POSITION(0.0f, 0.0f, 0.0f);
        const glm::vec3 SCALE(1.0f);
        const float ROTATION_SPEED = 0.5f;
    }
}

#endif //SOLAR_SYSTEM_CONFIG_H
