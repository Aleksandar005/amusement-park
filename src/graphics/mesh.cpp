#include "mesh.h"

void Mesh::create_cube() {
    // Cube corners: x, y, z
    float vertices[] = {
        -0.5f, -0.5f,  0.5f,  // 0 front bottom left
         0.5f, -0.5f,  0.5f,  // 1 front bottom right
         0.5f,  0.5f,  0.5f,  // 2 front top right
        -0.5f,  0.5f,  0.5f,  // 3 front top left
        -0.5f, -0.5f, -0.5f,  // 4 back bottom left
         0.5f, -0.5f, -0.5f,  // 5 back bottom right
         0.5f,  0.5f, -0.5f,  // 6 back top right
        -0.5f,  0.5f, -0.5f   // 7 back top left
    };

    // Two triangles per face, counter-clockwise when looking at the face from outside
    unsigned int indices[] = {
        0, 1, 2,  0, 2, 3,  // front
        5, 4, 7,  5, 7, 6,  // back
        4, 0, 3,  4, 3, 7,  // left
        1, 5, 6,  1, 6, 2,  // right
        3, 2, 6,  3, 6, 7,  // top
        4, 5, 1,  4, 1, 0   // bottom
    };
    index_count = 36;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}
void Mesh::draw(const Shader& shader, const glm::mat4& model, const glm::vec3& color) const {
    shader.set_mat4("uModel", model);
    shader.set_vec3("uColor", color);

    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, (void*)0);
}

void Mesh::destroy() {
    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}