//
// Created by daria on 03.06.26.
//

#ifndef SOLAR_SYSTEM_MODEL_H
#define SOLAR_SYSTEM_MODEL_H


#pragma once
#include <string>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "Mesh.h"

class Model {
public:
    Model(const std::string& path);
    void Draw();

private:
    std::vector<Mesh> meshes;
    void loadModel(const std::string& path);
    void processNode(aiNode* node, const aiScene* scene);
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);
};



#endif //SOLAR_SYSTEM_MODEL_H
