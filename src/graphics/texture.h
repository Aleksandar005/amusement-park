#pragma once
#include <glad/gl.h>

class Texture {
public:
    void load(const char* filename);
    void bind() const;
    void destroy();

private:
    GLuint id = 0;
};