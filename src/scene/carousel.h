#pragma once
#include <glm/glm.hpp>
#include "graphics/shader.h"
#include "graphics/mesh.h"

class Carousel {
public:
    glm::vec3 position;
    float angle = 0.0f;  // current rotation in radians
    float speed = 0.8f;  // radians per second

    Carousel(glm::vec3 position);

    void update(float delta_time);
    void draw(const Shader& shader, const Mesh& cube) const;
};