#include "carousel.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

static void draw_part(const Shader& shader, const Mesh& cube, const glm::mat4& model, glm::vec3 color) {
    shader.set_mat4("uModel", model);
    shader.set_vec3("uColor", color);
    cube.draw();
}

Carousel::Carousel(glm::vec3 position) {
    this->position = position;
}

void Carousel::update(float delta_time) {
    angle += speed * delta_time;
}

void Carousel::draw(const Shader& shader, const Mesh& cube) const {
    glm::vec3 up(0.0f, 1.0f, 0.0f);

    // Level 1: the whole ride, placed in the world
    glm::mat4 base = glm::translate(glm::mat4(1.0f), position);

    // Center pillar does not rotate
    glm::mat4 pillar = glm::translate(base, glm::vec3(0.0f, 1.3f, 0.0f));
    draw_part(shader, cube, glm::scale(pillar, glm::vec3(0.3f, 2.6f, 0.3f)), glm::vec3(0.9f, 0.9f, 0.9f));

    // Level 2: everything that spins, relative to the base
    glm::mat4 rotor = glm::rotate(base, angle, up);

    glm::mat4 platform = glm::translate(rotor, glm::vec3(0.0f, 0.1f, 0.0f));
    draw_part(shader, cube, glm::scale(platform, glm::vec3(4.0f, 0.2f, 4.0f)), glm::vec3(0.6f, 0.4f, 0.2f));

    glm::mat4 roof = glm::translate(rotor, glm::vec3(0.0f, 2.7f, 0.0f));
    draw_part(shader, cube, glm::scale(roof, glm::vec3(4.4f, 0.2f, 4.4f)), glm::vec3(0.9f, 0.2f, 0.2f));

    glm::vec3 seat_colors[3] = {
        glm::vec3(1.0f, 0.9f, 0.3f),
        glm::vec3(0.2f, 0.4f, 0.9f),
        glm::vec3(0.3f, 0.8f, 0.4f)
    };

    // Level 3: six seats, each turned 60 degrees from the previous one
    for (int i = 0; i < 6; i++) {
        glm::mat4 arm = glm::rotate(rotor, glm::radians(60.0f * i), up);

        // Thin pole from the platform to the roof
        glm::mat4 pole = glm::translate(arm, glm::vec3(1.5f, 1.4f, 0.0f));
        draw_part(shader, cube, glm::scale(pole, glm::vec3(0.05f, 2.4f, 0.05f)), glm::vec3(0.8f, 0.8f, 0.8f));

        // Seat slides up and down the pole, every seat a bit out of step
        float bob = 0.25f * sin(angle * 3.0f + i);
        glm::mat4 seat = glm::translate(arm, glm::vec3(1.5f, 1.0f + bob, 0.0f));
        draw_part(shader, cube, glm::scale(seat, glm::vec3(0.5f, 0.4f, 0.5f)), seat_colors[i % 3]);
    }
}