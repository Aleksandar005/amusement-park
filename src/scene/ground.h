#pragma once
#include "graphics/shader.h"
#include "graphics/mesh.h"
#include "graphics/texture.h"

class Ground {
public:
    Ground();

    void draw(const Shader& shader, const Mesh& cube) const;
    void destroy();

private:
    Texture grass;
};