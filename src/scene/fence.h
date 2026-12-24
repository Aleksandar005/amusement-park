#pragma once
#include "graphics/shader.h"
#include "graphics/mesh.h"

// Round fence around the carousel, with an entrance at the front
class Fence {
public:
    void draw(const Shader& shader, const Mesh& cube) const;
};