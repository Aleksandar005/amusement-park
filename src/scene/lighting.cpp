#include "lighting.h"

static const float CHANGE_SPEED = 0.5f; // the change takes 2 seconds

static const glm::vec3 DAY_SKY(0.53f, 0.81f, 0.92f);
static const glm::vec3 DAY_AMBIENT(0.4f, 0.4f, 0.4f);
static const glm::vec3 SUN_COLOR(1.0f, 0.95f, 0.85f);
static const glm::vec3 SUN_DIRECTION(0.5f, 0.8f, 0.6f); // from the scene to the sun

static const glm::vec3 NIGHT_SKY(0.02f, 0.03f, 0.08f);
static const glm::vec3 NIGHT_AMBIENT(0.12f, 0.14f, 0.25f);
static const glm::vec3 MOON_COLOR(0.25f, 0.3f, 0.5f);
static const glm::vec3 MOON_DIRECTION(-0.6f, 0.7f, 0.4f);
static const glm::vec3 LAMP_COLOR(1.0f, 0.75f, 0.4f); // warm yellow
static const glm::vec3 STREET_LAMP_COLOR(1.0f, 0.85f, 0.6f);

void Lighting::toggle_night() {
    is_night = !is_night;
}

void Lighting::toggle_lamps() {
    lamps_on = !lamps_on;
}

void Lighting::update(float delta_time) {
    if (is_night) {
        night += CHANGE_SPEED * delta_time;
    } else {
        night -= CHANGE_SPEED * delta_time;
    }
    night = glm::clamp(night, 0.0f, 1.0f);
}

glm::vec3 Lighting::sky_color() const {
    return glm::mix(DAY_SKY, NIGHT_SKY, night);
}

// Street lamps slowly turn on as the night comes
glm::vec3 Lighting::street_lamp_color() const {
    return STREET_LAMP_COLOR * night;
}

void Lighting::send_to(const Shader& shader) const {
    shader.set_vec3("uAmbientColor", glm::mix(DAY_AMBIENT, NIGHT_AMBIENT, night));
    shader.set_vec3("uSunColor", glm::mix(SUN_COLOR, MOON_COLOR, night));
    shader.set_vec3("uSunDirection", glm::mix(SUN_DIRECTION, MOON_DIRECTION, night));
    shader.set_vec3("uLampColor", lamps_on ? LAMP_COLOR : glm::vec3(0.0f));
}