#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "shader.h"
#include "texture.h"

class Mesh {
public:
    void create_cube();

    // One color, or a texture repeated uv_scale times
    void draw(const Shader& shader, const glm::mat4& model, const glm::vec3& color) const;
    void draw(const Shader& shader, const glm::mat4& model, const Texture& texture, const glm::vec2& uv_scale) const;
    void destroy();

private:
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
    int index_count = 0;

    void draw_triangles() const;
};