#include "ground.h"
#include <glm/gtc/matrix_transform.hpp>

Ground::Ground() {
    grass.load("grass.png");
}

void Ground::draw(const Shader& shader, const Mesh& cube) const {
    // The cube squashed into a wide, thin plate
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.55f, 0.0f));
    model = glm::scale(model, glm::vec3(10.0f, 0.1f, 10.0f));

    cube.draw(shader, model, grass, glm::vec2(4.0f, 4.0f));
}

void Ground::destroy() {
    grass.destroy();
}