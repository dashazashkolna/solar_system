//
// Created by daria on 04.06.26.
//

#include "Scene.h"
#include "Config.h"

Scene::Scene()
    : light(Config::Lighting::LIGHT_POS, Config::Lighting::LIGHT_COLOR),
      lastX(Config::SCR_WIDTH / 2.0f),
      lastY(Config::SCR_HEIGHT / 2.0f),
      firstMouse(true),
      sunPosition(0.0f, 0.0f, 0.0f) {
    focusOnSun();
}

void Scene::focusOnSun() {
    camera.Position = glm::vec3(0.0f, 4.0f, 20.0f);
    camera.Front = glm::normalize(sunPosition - camera.Position);
    camera.Yaw = -90.0f;
    camera.Pitch = 0.0f;
    camera.updateCameraVectors();
}

void Scene::focusOnPlanet(const glm::vec3& planetPosition) {
    camera.Position = planetPosition + glm::vec3(3.0f, 2.0f, 3.0f);
    camera.Front = glm::normalize(planetPosition - camera.Position);
    camera.Yaw = glm::degrees(atan2(camera.Front.z, camera.Front.x));
    camera.Pitch = glm::degrees(asin(camera.Front.y));
    camera.updateCameraVectors();
}

void Scene::setup() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);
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

    // Натисніть R, щоб повернути фокус на Сонце
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        focusOnSun();
    }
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