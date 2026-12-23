#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

void Camera::rotate(float yaw_change, float pitch_change) {
    goal_yaw += yaw_change;
    goal_pitch += pitch_change;

    // Stay above the ground and never look straight down
    goal_pitch = glm::clamp(goal_pitch, 5.0f, 85.0f);
}

void Camera::zoom(float amount) {
    goal_distance -= amount;
    goal_distance = glm::clamp(goal_distance, 4.0f, 20.0f);
}

void Camera::move(float forward, float right, float up) {
    float yaw_rad = glm::radians(yaw);

    // Directions along the ground, as seen from the camera
    glm::vec3 forward_dir(-sin(yaw_rad), 0.0f, -cos(yaw_rad));
    glm::vec3 right_dir(cos(yaw_rad), 0.0f, -sin(yaw_rad));

    goal_target += forward_dir * forward + right_dir * right;
    goal_target.y += up;

    // Do not leave the scene
    goal_target = glm::clamp(goal_target, glm::vec3(-5.0f, 0.5f, -5.0f), glm::vec3(5.0f, 4.0f, 5.0f));
}

void Camera::go_to(float new_yaw, float new_pitch, float new_distance) {
    goal_target = glm::vec3(0.0f, 1.0f, 0.0f); // back to the carousel
    goal_yaw = new_yaw;
    goal_pitch = new_pitch;
    goal_distance = new_distance;

    // Take the shorter way around the circle
    while (yaw - goal_yaw > 180.0f) {
        yaw -= 360.0f;
    }
    while (yaw - goal_yaw < -180.0f) {
        yaw += 360.0f;
    }
}

void Camera::update(float delta_time) {
    // Every frame cover a part of the remaining way
    float part = glm::min(6.0f * delta_time, 1.0f);

    target += (goal_target - target) * part;
    yaw += (goal_yaw - yaw) * part;
    pitch += (goal_pitch - pitch) * part;
    distance += (goal_distance - distance) * part;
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

