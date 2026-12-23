#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 target = glm::vec3(0.0f, 1.0f, 0.0f); // point the camera looks at
    float yaw = 0.0f; // angle around the target, in degrees
    float pitch = 20.0f; // height angle, in degrees
    float distance = 9.0f; // how far the camera is from the target
    float fov = 60.0f; // vertical field of view in degrees

    void rotate(float yaw_change, float pitch_change);
    void zoom(float amount);
    void move(float forward, float right, float up);
    void go_to(float new_yaw, float new_pitch, float new_distance);
    void update(float delta_time);

    glm::vec3 position() const;
    glm::mat4 view_matrix() const;
    glm::mat4 projection_matrix(float aspect) const;

private:
    // Where the camera is heading, update() slowly moves it there
    glm::vec3 goal_target = target;
    float goal_yaw = yaw;
    float goal_pitch = pitch;
    float goal_distance = distance;
};