#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 target = glm::vec3(0.0f, 1.0f, 0.0f);
    float yaw = 0.0f; // levo-desno, u stepenima
    float pitch = 20.0f; // gore-dole, u stepenima
    float distance = 9.0f;
    float fov = 60.0f;

    void rotate(float yaw_change, float pitch_change);
    void zoom(float amount);
    void move(float forward, float right, float up);
    void go_to(float new_yaw, float new_pitch, float new_distance);
    void update(float delta_time);

    glm::vec3 position() const;
    glm::mat4 view_matrix() const;
    glm::mat4 projection_matrix(float aspect) const;

private:
    // Gde kamera treba da stigne, update() je polako vodi tamo
    glm::vec3 goal_target = target;
    float goal_yaw = yaw;
    float goal_pitch = pitch;
    float goal_distance = distance;
};