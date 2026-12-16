#pragma once
#include <glm/glm.hpp>

class Camera {
    public:
    glm::vec3 position = glm::vec3(0.0f, 1.5f, 3.0f);
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 0.0f);
    float fov = 60.0f; // vertical field of view in degrees

    glm::mat4 view_matrix() const;
    glm::mat4 projection_matrix(float aspect) const;
};