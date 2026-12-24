#include "spotlights.h"
#include <glm/gtc/matrix_transform.hpp>
#include <string>

static const int SPOT_COUNT = 4; // mora isto i u basic.frag
static const float SPOT_RADIUS = 6.2f;
static const float SPOT_HEIGHT = 4.0f;
static const float SPOT_TILT = 24.0f; // koliko gledaju nadole
static const float GROUND_HEIGHT = -0.5f;
static const float SPOT_POWER = 2.0f;
static const glm::vec3 UP(0.0f, 1.0f, 0.0f);

static const glm::vec3 COLORS[SPOT_COUNT] = {
    glm::vec3(1.0f, 0.3f, 0.6f),
    glm::vec3(0.2f, 0.7f, 1.0f),
    glm::vec3(1.0f, 0.6f, 0.2f),
    glm::vec3(0.6f, 0.4f, 1.0f)
};

// Gde stoji reflektor i kuda gleda (niz -z osu)
static glm::mat4 spot_matrix(int index) {
    float angle = glm::radians(45.0f + 360.0f / SPOT_COUNT * index);

    glm::mat4 spot = glm::rotate(glm::mat4(1.0f), angle, UP);
    spot = glm::translate(spot, glm::vec3(0.0f, SPOT_HEIGHT, SPOT_RADIUS));
    return glm::rotate(spot, glm::radians(-SPOT_TILT), glm::vec3(1.0f, 0.0f, 0.0f));
}

void Spotlights::toggle() {
    is_on = !is_on;
}

void Spotlights::send_to(const Shader& shader) const {
    for (int i = 0; i < SPOT_COUNT; i++) {
        glm::mat4 spot = spot_matrix(i);
        glm::vec3 position = glm::vec3(spot * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
        glm::vec3 direction = glm::vec3(spot * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f));
        glm::vec3 color = is_on ? COLORS[i] * SPOT_POWER : glm::vec3(0.0f);

        std::string index = "[" + std::to_string(i) + "]";
        shader.set_vec3(("uSpotPositions" + index).c_str(), position);
        shader.set_vec3(("uSpotDirections" + index).c_str(), direction);
        shader.set_vec3(("uSpotColors" + index).c_str(), color);
    }
}

void Spotlights::draw(const Shader& shader, const Mesh& cube) const {
    glm::vec3 dark_gray(0.25f, 0.25f, 0.28f);

    for (int i = 0; i < SPOT_COUNT; i++) {
        glm::mat4 spot = spot_matrix(i);

        glm::mat4 box = glm::scale(spot, glm::vec3(0.35f, 0.35f, 0.45f));
        cube.draw(shader, box, dark_gray);

        glm::vec3 position = glm::vec3(spot[3]);
        float height = position.y - GROUND_HEIGHT;
        glm::mat4 pole = glm::translate(glm::mat4(1.0f), position - UP * (height / 2.0f));
        pole = glm::scale(pole, glm::vec3(0.08f, height, 0.08f));
        cube.draw(shader, pole, dark_gray);

        glm::mat4 glass = glm::translate(spot, glm::vec3(0.0f, 0.0f, -0.23f));
        glass = glm::scale(glass, glm::vec3(0.27f, 0.27f, 0.02f));
        shader.set_vec3("uGlowColor", is_on ? COLORS[i] : glm::vec3(0.0f));
        cube.draw(shader, glass, COLORS[i]);
        shader.set_vec3("uGlowColor", glm::vec3(0.0f));
    }
}
