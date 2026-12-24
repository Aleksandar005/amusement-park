#include "fence.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

static const int SECTION_COUNT = 16;
static const int PICKET_COUNT = 4;
static const float FENCE_RADIUS = 3.5f;
static const float POST_HEIGHT = 0.8f;
static const float PICKET_HEIGHT = 0.6f;
static const float GROUND_HEIGHT = -0.5f;
static const glm::vec3 UP(0.0f, 1.0f, 0.0f);
static const glm::vec3 RED(0.75f, 0.15f, 0.15f);
static const glm::vec3 WHITE(0.9f, 0.9f, 0.85f);

static void draw_box(const Shader& shader, const Mesh& cube, const glm::mat4& section,
                     glm::vec3 center, glm::vec3 size, glm::vec3 color) {
    glm::mat4 box = glm::translate(section, center);
    box = glm::scale(box, size);
    cube.draw(shader, box, color);
}

void Fence::draw(const Shader& shader, const Mesh& cube) const {
    // Duzina jednog dela, da nema rupa izmedju njih
    float section_angle = glm::radians(360.0f / SECTION_COUNT);
    float length = 2.0f * FENCE_RADIUS * tan(section_angle / 2.0f);

    for (int i = 0; i < SECTION_COUNT; i++) {
        // Prvo se okrene, pa se odmakne od centra
        glm::mat4 section = glm::rotate(glm::mat4(1.0f), section_angle * i, UP);
        section = glm::translate(section, glm::vec3(0.0f, GROUND_HEIGHT, FENCE_RADIUS));

        draw_box(shader, cube, section, glm::vec3(-length / 2.0f, POST_HEIGHT / 2.0f, 0.0f),
                 glm::vec3(0.1f, POST_HEIGHT, 0.1f), RED);

        // Ovde je ulaz, pa nema ograde
        if (i == 0) {
            continue;
        }

        draw_box(shader, cube, section, glm::vec3(0.0f, 0.2f, 0.0f), glm::vec3(length, 0.05f, 0.04f), WHITE);
        draw_box(shader, cube, section, glm::vec3(0.0f, 0.5f, 0.0f), glm::vec3(length, 0.05f, 0.04f), WHITE);

        for (int j = 1; j <= PICKET_COUNT; j++) {
            float x = -length / 2.0f + length * j / (PICKET_COUNT + 1);
            draw_box(shader, cube, section, glm::vec3(x, PICKET_HEIGHT / 2.0f, 0.0f),
                     glm::vec3(0.06f, PICKET_HEIGHT, 0.06f), WHITE);
        }
    }
}
