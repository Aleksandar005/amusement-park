#pragma once
#include <glm/glm.hpp>
#include "graphics/shader.h"
#include "graphics/mesh.h"

// Colored spotlights around the carousel, all pointed at its center
class Spotlights {
public:
    void toggle();
    void send_to(const Shader& shader) const;
    void draw(const Shader& shader, const Mesh& cube) const;

private:
    bool is_on = false;
};