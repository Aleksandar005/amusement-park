#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Camera::view_matrix() const {
    glm::vec3 world_up(0.0f, 1.0f, 0.0f);

    return glm::lookAt(position, target, world_up);
}

glm::mat4 Camera::projection_matrix(float aspect) const {
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
}
