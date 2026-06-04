//
// Created by daria on 04.06.26.
//

#include "Scene.h"
#include "Config.h"

Scene::Scene()
    : camera(glm::vec3(0.0f, 0.0f, 3.0f)),
      light(Config::Lighting::LIGHT_POS, Config::Lighting::LIGHT_COLOR),
      lastX(Config::SCR_WIDTH / 2.0f),
      lastY(Config::SCR_HEIGHT / 2.0f),
      firstMouse(true) {}

void Scene::setup() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);
}

void Scene::update(float deltaTime) {
    // Оновлення камери або інших елементів сцени
}

void Scene::processInput(GLFWwindow* window, float deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

void Scene::mouseCallback(double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;
    camera.ProcessMouseMovement(xoffset, yoffset);
}

glm::mat4 Scene::getProjection(int width, int height) {
    return glm::perspective(glm::radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
}

glm::mat4 Scene::getView() {
    return camera.GetViewMatrix();
}