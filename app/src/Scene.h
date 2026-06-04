//
// Created by daria on 04.06.26.
//

#ifndef SOLAR_SYSTEM_SCENE_H
#define SOLAR_SYSTEM_SCENE_H



#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Camera.h"
#include "PointLight.h"
#include "Material.h"

class Scene {
public:
    Camera camera;
    PointLight light;

    Scene();
    void setup();
    void update(float deltaTime);
    void processInput(GLFWwindow* window, float deltaTime);
    void mouseCallback(double xpos, double ypos);
    glm::mat4 getProjection(int width, int height);
    glm::mat4 getView();

private:
    float lastX, lastY;
    bool firstMouse;
};



#endif //SOLAR_SYSTEM_SCENE_H
