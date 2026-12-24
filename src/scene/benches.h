#pragma once
#include <glm/glm.hpp>
#include "graphics/shader.h"
#include "graphics/mesh.h"
#include "graphics/texture.h"

// Wooden benches outside the fence, all turned to the carousel
class Benches {
public:
    Benches();

    void draw(const Shader& shader, const Mesh& cube) const;
    void destroy();

private:
    Texture wood;

    void draw_legs(const Shader& shader, const Mesh& cube, const glm::mat4& bench) const;
    void draw_seat(const Shader& shader, const Mesh& cube, const glm::mat4& bench) const;
    void draw_back(const Shader& shader, const Mesh& cube, const glm::mat4& bench) const;
};
