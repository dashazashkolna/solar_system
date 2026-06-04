#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Config.h"
#include "Scene.h"
#include "SolarSystem.h"
#include "Shader.h"

float deltaTime = 0.0f;
float lastFrame = 0.0f;
Scene scene;
GLFWwindow* window = nullptr;

void initGLFW() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(Config::SCR_WIDTH, Config::SCR_HEIGHT,
                               "Solar System", NULL, NULL);
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, [](GLFWwindow* w, double x, double y) {
        scene.mouseCallback(x, y);
    });
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
}

int main() {
    initGLFW();
    scene.setup();

    Shader shader(Config::Paths::SHADER_VERT.c_str(),
                  Config::Paths::SHADER_FRAG.c_str());

    SolarSystem solarSystem(shader);

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        scene.processInput(window, deltaTime);

        glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = scene.getProjection(Config::SCR_WIDTH, Config::SCR_HEIGHT);
        glm::mat4 view = scene.getView();

        solarSystem.setShaderUniforms(projection, view, scene.camera.Position);

        shader.setVec3("lightPos", scene.light.position);
        shader.setVec3("lightColor", scene.light.color);
        shader.setFloat("lightConstant", scene.light.constant);
        shader.setFloat("lightLinear", scene.light.linear);
        shader.setFloat("lightQuadratic", scene.light.quadratic);

        solarSystem.update(deltaTime);
        solarSystem.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}