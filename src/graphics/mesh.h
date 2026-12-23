#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "shader.h"

class Mesh {
public:
    void create_cube();
    void draw(const Shader& shader, const glm::mat4& model, const glm::vec3& color) const;
    void destroy();

private:
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
    int index_count = 0;
};