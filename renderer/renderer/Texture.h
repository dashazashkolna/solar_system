//
// Created by daria on 03.06.26.
//

#ifndef SOLAR_SYSTEM_TEXTURE_H
#define SOLAR_SYSTEM_TEXTURE_H



#pragma once
#include <glad/glad.h>
#include <string>

class Texture {
public:
    unsigned int ID;
    Texture(const char* path);
    void bind(unsigned int slot = 0);

private:
    void loadTexture(const char* path);
};



#endif //SOLAR_SYSTEM_TEXTURE_H
