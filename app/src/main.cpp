#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Config.h"
#include "Scene.h"
#include "SolarSystem.h"
#include "Shader.h"
#include "Skybox.h"
#include "Texture.h"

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

    Shader skyboxShader(Config::Paths::SKYBOX_VERT.c_str(),
                        Config::Paths::SKYBOX_FRAG.c_str());
    Texture starTexture(Config::Paths::SKYBOX_TEXTURE.c_str());

    Shader planetShader(Config::Paths::PLANET_VERT.c_str(),
                        Config::Paths::PLANET_FRAG.c_str());

    Shader sunShader(Config::Paths::SUN_VERT.c_str(),
                     Config::Paths::SUN_FRAG.c_str());

    Skybox skybox(&starTexture, &skyboxShader);
    SolarSystem solarSystem(planetShader, sunShader);

    std::cout << "=== Solar System ===" << std::endl;
    std::cout << "Controls: WASD - move camera, Mouse - look around" << std::endl;
    std::cout << "R - focus on Sun" << std::endl;
    std::cout << "E - focus on Earth" << std::endl;

    static bool lastE = false;

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        scene.processInput(window, deltaTime);

        bool currentE = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
        if (currentE && !lastE) {
            glm::vec3 earthPos = solarSystem.getEarthPosition();
            scene.focusOnPlanet(earthPos);
            std::cout << "Focusing on Earth at position: ("
                      << earthPos.x << ", " << earthPos.y << ", " << earthPos.z << ")" << std::endl;
        }
        lastE = currentE;

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = scene.getProjection(Config::SCR_WIDTH, Config::SCR_HEIGHT);
        glm::mat4 view = scene.getView();

        glDepthMask(GL_FALSE);
        skybox.draw(projection, view);
        glDepthMask(GL_TRUE);

        glEnable(GL_DEPTH_TEST);
        solarSystem.update(deltaTime);
        solarSystem.draw(projection, view, scene.camera.Position);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}