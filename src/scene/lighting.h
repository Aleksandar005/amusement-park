#pragma once
#include <glm/glm.hpp>
#include "graphics/shader.h"

class Lighting {
public:
    void toggle_night();
    void toggle_lamps();
    void update(float delta_time);

    glm::vec3 sky_color() const;
    glm::vec3 street_lamp_color() const;
    void send_to(const Shader& shader) const;

private:
    bool is_night = false;
    bool lamps_on = false;
    float night = 0.0f; // 0 = day, 1 = night, in between while changing
};