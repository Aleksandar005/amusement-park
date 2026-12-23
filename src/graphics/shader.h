#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>

class Shader {
public:
    Shader(const char* vertex_file, const char* fragment_file);

    void use() const;
    void set_int(const char* name, int value) const;
    void set_vec2(const char* name, const glm::vec2& value) const;
    void set_vec3(const char* name, const glm::vec3& value) const;
    void set_mat4(const char* name, const glm::mat4& value) const;
    void destroy();

private:
    GLuint id;
};