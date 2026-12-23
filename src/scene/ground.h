#pragma once
#include "graphics/shader.h"
#include "graphics/mesh.h"

class Ground {
public:
    void draw(const Shader& shader, const Mesh& cube) const;
};