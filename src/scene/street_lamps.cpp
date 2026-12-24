#include "street_lamps.h"
#include <glm/gtc/matrix_transform.hpp>
#include <string>

static const int STREET_LAMP_COUNT = 4; // same number as in basic.frag
static const float LAMP_ANGLES[STREET_LAMP_COUNT] = { 25.0f, 155.0f, 205.0f, 335.0f }; // the entrance is at 0
static const float LAMP_RADIUS = 4.2f; // distance from the center
static const float POST_HEIGHT = 2.0f;
static const float BULB_SIZE = 0.24f;
static const float LAMP_POWER = 3.0f; // brightness of the light around the lamp
static const float GROUND_HEIGHT = -0.5f; // top of the grass
static const glm::vec3 UP(0.0f, 1.0f, 0.0f);
static const glm::vec3 DARK_GRAY(0.25f, 0.25f, 0.28f);
static const glm::vec3 GLASS(0.9f, 0.88f, 0.8f);

// The place on the grass where one lamp stands
static glm::mat4 lamp_matrix(int index) {
    glm::mat4 lamp = glm::rotate(glm::mat4(1.0f), glm::radians(LAMP_ANGLES[index]), UP);
    return glm::translate(lamp, glm::vec3(0.0f, GROUND_HEIGHT, LAMP_RADIUS));
}

// Center of the bulb, relative to the lamp
static glm::vec3 bulb_center() {
    return glm::vec3(0.0f, POST_HEIGHT + BULB_SIZE / 2.0f, 0.0f);
}

void StreetLamps::send_to(const Shader& shader, const glm::vec3& light_color) const {
    shader.set_vec3("uStreetLampColor", light_color * LAMP_POWER);

    for (int i = 0; i < STREET_LAMP_COUNT; i++) {
        glm::vec3 position = glm::vec3(lamp_matrix(i) * glm::vec4(bulb_center(), 1.0f));
        std::string name = "uStreetLampPositions[" + std::to_string(i) + "]";
        shader.set_vec3(name.c_str(), position);
    }
}

void StreetLamps::draw(const Shader& shader, const Mesh& cube, const glm::vec3& light_color) const {
    for (int i = 0; i < STREET_LAMP_COUNT; i++) {
        glm::mat4 lamp = lamp_matrix(i);

        glm::mat4 foot = glm::translate(lamp, glm::vec3(0.0f, 0.05f, 0.0f));
        foot = glm::scale(foot, glm::vec3(0.25f, 0.1f, 0.25f));
        cube.draw(shader, foot, DARK_GRAY);

        glm::mat4 post = glm::translate(lamp, glm::vec3(0.0f, POST_HEIGHT / 2.0f, 0.0f));
        post = glm::scale(post, glm::vec3(0.08f, POST_HEIGHT, 0.08f));
        cube.draw(shader, post, DARK_GRAY);

        glm::mat4 cap = glm::translate(lamp, glm::vec3(0.0f, POST_HEIGHT + BULB_SIZE + 0.03f, 0.0f));
        cap = glm::scale(cap, glm::vec3(0.34f, 0.06f, 0.34f));
        cube.draw(shader, cap, DARK_GRAY);

        // The bulb glows on its own, like the glass of a spotlight
        glm::mat4 bulb = glm::translate(lamp, bulb_center());
        bulb = glm::scale(bulb, glm::vec3(BULB_SIZE));
        shader.set_vec3("uGlowColor", light_color);
        cube.draw(shader, bulb, GLASS);
        shader.set_vec3("uGlowColor", glm::vec3(0.0f));
    }
}
