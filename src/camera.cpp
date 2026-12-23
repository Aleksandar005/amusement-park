#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

void Camera::rotate(float yaw_change, float pitch_change) {
    yaw += yaw_change;;
    pitch += pitch_change;

    // Stay above the ground and never look straight down
    pitch = glm::clamp(pitch, 5.0f, 85.0f);
}

void Camera::zoom(float amount) {
    distance -= amount;
    distance = glm::clamp(distance, 4.0f, 20.0f);
}

glm::vec3 Camera::position() const {
    float yaw_rad = glm::radians(yaw);
    float pitch_rad = glm::radians(pitch);

    glm::vec3 offset;
    offset.x = distance * cos(pitch_rad) * sin(yaw_rad);
    offset.y = distance * sin(pitch_rad);
    offset.z = distance * cos(pitch_rad) * cos(yaw_rad);

    return target + offset;
}

glm::mat4 Camera::view_matrix() const {
    glm::vec3 world_up(0.0f, 1.0f, 0.0f);

    return glm::lookAt(position(), target, world_up);
}

glm::mat4 Camera::projection_matrix(float aspect) const {
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
}

