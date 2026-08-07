#pragma once

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Global.hpp"

class MeshData
{
    public:
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    unsigned int indexCount;
    bool LoadModel(const std::string &path);
    void destroy();
};

