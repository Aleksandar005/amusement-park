#pragma once
#include <glm/glm.hpp>
#include "graphics/shader.h"
#include "graphics/mesh.h"

class StreetLamps {
public:
    void send_to(const Shader& shader, const glm::vec3& light_color) const;
    void draw(const Shader& shader, const Mesh& cube, const glm::vec3& light_color) const;
};
