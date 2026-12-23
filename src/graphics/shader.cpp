#include "shader.h"
#include <glm/gtc/type_ptr.hpp>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

static string read_file(const char* filename) {
    string path = string(SHADER_DIR) + "/" + filename;
    ifstream file(path);
    if (!file) {
        printf("Can't open shader: %s\n", path.c_str());
        return "";
    }

    stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

static GLuint compile_shader(GLenum type, const char* filename) {
    string source = read_file(filename);
    const char* code = source.c_str();

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, NULL);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        printf("%s:\n%s\n", filename, log);
    }

    return shader;
}

Shader::Shader(const char* vertex_file, const char* fragment_file) {
    GLuint vertex = compile_shader(GL_VERTEX_SHADER, vertex_file);
    GLuint fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_file);

    id = glCreateProgram();
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint ok;
    glGetProgramiv(id, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(id, sizeof(log), NULL, log);
        printf("Program link error:\n%s\n", log);
    }
}

void Shader::use() const {
    glUseProgram(id);
}

void Shader::set_int(const char* name, int value) const {
    glUniform1i(glGetUniformLocation(id, name), value);
}

void Shader::set_vec2(const char *name, const glm::vec2 &value) const {
    glUniform2fv(glGetUniformLocation(id, name), 1, glm::value_ptr(value));
}

void Shader::set_vec3(const char* name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(id, name), 1, glm::value_ptr(value));
}

void Shader::set_mat4(const char* name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(id, name), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::destroy() {
    glDeleteProgram(id);
}