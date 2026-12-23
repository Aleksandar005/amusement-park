#include "carousel.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <string>

static const int SEAT_COUNT = 6;
static const float SEAT_RADIUS = 1.5f; // distance from the center
static const float SEAT_HEIGHT = 1.0f;
static const float BOB_HEIGHT = 0.25f; // how far seats move up and down
static const float HORSE_SIZE = 1.2f; // length from nose to tail
static const float LAMP_SIZE = 0.12f;
static const glm::vec3 UP(0.0f, 1.0f, 0.0f);

// Lamps hang below the edge of the roof: in the corners and between them
static const int LAMP_COUNT = 8; // same number as in basic.frag
static const glm::vec3 LAMPS[LAMP_COUNT] = {
    glm::vec3(-2.1f, 2.54f, -2.1f),
    glm::vec3( 0.0f, 2.54f, -2.1f),
    glm::vec3( 2.1f, 2.54f, -2.1f),
    glm::vec3( 2.1f, 2.54f,  0.0f),
    glm::vec3( 2.1f, 2.54f,  2.1f),
    glm::vec3( 0.0f, 2.54f,  2.1f),
    glm::vec3(-2.1f, 2.54f,  2.1f),
    glm::vec3(-2.1f, 2.54f,  0.0f)
};

Carousel::Carousel(glm::vec3 position) {
    this->position = position;

    wood.load("wood.png");
    roof_stripes.load("roof.png");
    pillar_stripes.load("pillar.png");
    horse.load_obj("horse.obj");
    horse_colors[0].load("horse.png");
    horse_colors[1].load("horse_brown.png");
    horse_colors[2].load("horse_black.png");
}

void Carousel::update(float delta_time) {
    angle += speed * delta_time;
}

glm::mat4 Carousel::rotor_matrix() const {
    glm::mat4 base = glm::translate(glm::mat4(1.0f), position);
    return glm::rotate(base, angle, UP);
}

void Carousel::send_lamps_to(const Shader& shader) const {
    glm::mat4 rotor = rotor_matrix();

    for (int i = 0; i < LAMP_COUNT; i++) {
        // The lamp spins with the roof, the shader needs its place in the world
        glm::vec3 world_position = glm::vec3(rotor * glm::vec4(LAMPS[i], 1.0f));
        std::string name = "uLampPositions[" + std::to_string(i) + "]";
        shader.set_vec3(name.c_str(), world_position);
    }
}

void Carousel::draw(const Shader& shader, const Mesh& cube) const {
    // Level 1: the whole ride, placed in the world
    glm::mat4 base = glm::translate(glm::mat4(1.0f), position);
    draw_pillar(shader, cube, base);

    // Level 2: everything that spins, relative to the base
    glm::mat4 rotor = rotor_matrix();
    draw_platform_and_roof(shader, cube, rotor);
    draw_lamps(shader, cube, rotor);

    // Level 3: seats, relative to the rotor
    for (int i = 0; i < SEAT_COUNT; i++) {
        draw_seat(shader, cube, rotor, i);
    }
}

void Carousel::destroy() {
    wood.destroy();
    roof_stripes.destroy();
    pillar_stripes.destroy();
    horse.destroy();
    for (Texture& texture : horse_colors) {
        texture.destroy();
    }
}

void Carousel::draw_pillar(const Shader& shader, const Mesh& cube, const glm::mat4& base) const {
    glm::mat4 pillar = glm::translate(base, glm::vec3(0.0f, 1.3f, 0.0f));
    pillar = glm::scale(pillar, glm::vec3(0.3f, 2.6f, 0.3f));
    cube.draw(shader, pillar, pillar_stripes, glm::vec2(1.0f, 6.0f));
}

void Carousel::draw_platform_and_roof(const Shader& shader, const Mesh& cube, const glm::mat4& rotor) const {
    glm::mat4 platform = glm::translate(rotor, glm::vec3(0.0f, 0.1f, 0.0f));
    platform = glm::scale(platform, glm::vec3(4.0f, 0.2f, 4.0f));
    cube.draw(shader, platform, wood, glm::vec2(2.0f, 2.0f));

    glm::mat4 roof = glm::translate(rotor, glm::vec3(0.0f, 2.7f, 0.0f));
    roof = glm::scale(roof, glm::vec3(4.4f, 0.2f, 4.4f));
    cube.draw(shader, roof, roof_stripes, glm::vec2(6.0f, 1.0f));
}

void Carousel::draw_seat(const Shader& shader, const Mesh& cube, const glm::mat4& rotor, int index) const {
    // Seats are evenly spread around the circle
    float seat_angle = glm::radians(360.0f / SEAT_COUNT * index);
    glm::mat4 arm = glm::rotate(rotor, seat_angle, UP);

    // Thin pole from the platform to the roof
    glm::mat4 pole = glm::translate(arm, glm::vec3(SEAT_RADIUS, 1.4f, 0.0f));
    pole = glm::scale(pole, glm::vec3(0.05f, 2.4f, 0.05f));
    cube.draw(shader, pole, glm::vec3(0.8f, 0.8f, 0.8f));

    // Horse slides up and down the pole, every horse a bit out of step
    float bob = BOB_HEIGHT * sin(angle * 3.0f + index);
    glm::mat4 seat = glm::translate(arm, glm::vec3(SEAT_RADIUS, SEAT_HEIGHT + bob, 0.0f));
    seat = glm::scale(seat, glm::vec3(HORSE_SIZE));
    horse.draw(shader, seat, horse_colors[index % 3], glm::vec2(1.0f, 1.0f));
}

void Carousel::draw_lamps(const Shader& shader, const Mesh& cube, const glm::mat4& rotor) const {
    shader.set_int("uIsLamp", 1);
    for (int i = 0; i < LAMP_COUNT; i++) {
        glm::mat4 lamp = glm::translate(rotor, LAMPS[i]);
        lamp = glm::scale(lamp, glm::vec3(LAMP_SIZE));
        cube.draw(shader, lamp, glm::vec3(0.9f, 0.85f, 0.7f));
    }
    shader.set_int("uIsLamp", 0);
}
