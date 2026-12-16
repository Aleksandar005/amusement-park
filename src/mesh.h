#pragma once
#include <glad/gl.h>

class Mesh {
public:
    void create_cube();
    void draw() const;
    void destroy();

private:
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
    int index_count = 0;
};