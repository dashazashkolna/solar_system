//
// Created by daria on 03.06.26.
//

#ifndef SOLAR_SYSTEM_SHADER_H
#define SOLAR_SYSTEM_SHADER_H

#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

class Shader {
public:
    unsigned int ID;
    Shader(const char* vertexPath, const char* fragmentPath);
    void use();
    void setMat4(const std::string& name, const glm::mat4& mat);
    void setMat3(const std::string& name, const glm::mat3& mat);
    void setVec3(const std::string& name, const glm::vec3& value);
    void setFloat(const std::string& name, float value);
    void setInt(const std::string& name, int value);
};



#endif //SOLAR_SYSTEM_SHADER_H
