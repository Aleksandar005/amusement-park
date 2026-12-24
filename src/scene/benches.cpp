#include "benches.h"
#include <glm/gtc/matrix_transform.hpp>

static const int BENCH_COUNT = 3;
static const float BENCH_ANGLES[BENCH_COUNT] = { 90.0f, 180.0f, 270.0f }; // the entrance is at 0
static const float BENCH_RADIUS = 4.2f; // distance from the center
static const float BENCH_LENGTH = 1.4f;
static const float SEAT_HEIGHT = 0.35f;
static const float BACK_TILT = 12.0f; // how much the back leans, in degrees
static const float GROUND_HEIGHT = -0.5f; // top of the grass
static const glm::vec3 UP(0.0f, 1.0f, 0.0f);
static const glm::vec3 DARK_GRAY(0.25f, 0.25f, 0.28f);

Benches::Benches() {
    wood.load("wood.png");
}

void Benches::draw(const Shader& shader, const Mesh& cube) const {
    for (int i = 0; i < BENCH_COUNT; i++) {
        // Turn, then move away from the center, same as the fence
        glm::mat4 bench = glm::rotate(glm::mat4(1.0f), glm::radians(BENCH_ANGLES[i]), UP);
        bench = glm::translate(bench, glm::vec3(0.0f, GROUND_HEIGHT, BENCH_RADIUS));

        draw_legs(shader, cube, bench);
        draw_seat(shader, cube, bench);
        draw_back(shader, cube, bench);
    }
}

void Benches::destroy() {
    wood.destroy();
}

void Benches::draw_legs(const Shader& shader, const Mesh& cube, const glm::mat4& bench) const {
    float x = BENCH_LENGTH / 2.0f - 0.15f;

    // side is -1 for the left leg and 1 for the right one
    for (int side = -1; side <= 1; side += 2) {
        glm::mat4 leg = glm::translate(bench, glm::vec3(x * side, SEAT_HEIGHT / 2.0f, 0.0f));
        leg = glm::scale(leg, glm::vec3(0.06f, SEAT_HEIGHT, 0.4f));
        cube.draw(shader, leg, DARK_GRAY);
    }
}

void Benches::draw_seat(const Shader& shader, const Mesh& cube, const glm::mat4& bench) const {
    // Three planks with small gaps between them
    for (int i = -1; i <= 1; i++) {
        glm::mat4 plank = glm::translate(bench, glm::vec3(0.0f, SEAT_HEIGHT, 0.15f * i));
        plank = glm::scale(plank, glm::vec3(BENCH_LENGTH, 0.05f, 0.12f));
        cube.draw(shader, plank, wood, glm::vec2(1.0f, 0.25f));
    }
}

void Benches::draw_back(const Shader& shader, const Mesh& cube, const glm::mat4& bench) const {
    // Move to the rear edge of the seat first, so the back leans around that edge
    glm::mat4 back = glm::translate(bench, glm::vec3(0.0f, SEAT_HEIGHT, 0.22f));
    back = glm::rotate(back, glm::radians(BACK_TILT), glm::vec3(1.0f, 0.0f, 0.0f));

    for (int i = 0; i < 2; i++) {
        glm::mat4 plank = glm::translate(back, glm::vec3(0.0f, 0.18f + 0.17f * i, 0.0f));
        plank = glm::scale(plank, glm::vec3(BENCH_LENGTH, 0.13f, 0.04f));
        cube.draw(shader, plank, wood, glm::vec2(1.0f, 0.25f));
    }

    // Metal bars that hold the planks, one above each leg
    float x = BENCH_LENGTH / 2.0f - 0.15f;
    for (int side = -1; side <= 1; side += 2) {
        glm::mat4 bar = glm::translate(back, glm::vec3(x * side, 0.2f, 0.035f));
        bar = glm::scale(bar, glm::vec3(0.06f, 0.44f, 0.03f));
        cube.draw(shader, bar, DARK_GRAY);
    }
}
