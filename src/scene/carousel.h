#pragma once
#include <glm/glm.hpp>
#include "graphics/shader.h"
#include "graphics/mesh.h"
#include "graphics/texture.h"

class Carousel {
public:
    glm::vec3 position;
    float angle = 0.0f;  // current rotation in radians
    float speed = 0.8f;  // radians per second

    Carousel(glm::vec3 position);

    void update(float delta_time);
    void send_lamps_to(const Shader& shader) const;
    void draw(const Shader& shader, const Mesh& cube) const;
    void destroy();

private:
    Texture wood;
    Texture roof_stripes;
    Texture pillar_stripes;
    Mesh horse;
    Texture horse_colors[3];

    glm::mat4 rotor_matrix() const;
    void draw_pillar(const Shader& shader, const Mesh& cube, const glm::mat4& base) const;
    void draw_platform_and_roof(const Shader& shader, const Mesh& cube, const glm::mat4& rotor) const;
    void draw_seat(const Shader& shader, const Mesh& cube, const glm::mat4& rotor, int index) const;
    void draw_lamps(const Shader& shader, const Mesh& cube, const glm::mat4& rotor) const;
};