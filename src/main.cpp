#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

static void on_glfw_error(int code, const char* message) {
    printf("GLFW error %d: %s\n", code, message);
}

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

static GLuint create_program(const char* vertex_file, const char* fragment_file) {
    GLuint vertex = compile_shader(GL_VERTEX_SHADER, vertex_file);
    GLuint fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_file);

    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint ok;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), NULL, log);
        printf("Program link error:\n%s\n", log);
    }

    return program;
}

int main() {
    glfwSetErrorCallback(on_glfw_error);

    if (!glfwInit()) {
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // required on macOS
#endif

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Amusement Park", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        printf("Failed to load OpenGL 3.3\n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glfwSwapInterval(1);

    GLuint program = create_program("basic.vert", "basic.frag");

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

    float face_colors[6][3] = {
        {1.0f, 0.5f, 0.2f},  // front - orange
        {0.6f, 0.2f, 0.8f},  // back - purple
        {0.2f, 0.7f, 0.3f},  // left - green
        {0.9f, 0.2f, 0.2f},  // right - red
        {1.0f, 0.9f, 0.3f},  // top - yellow
        {0.2f, 0.4f, 0.9f}   // bottom - blue
    };

    GLuint vao, vbo, ebo;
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

    GLint color_location = glGetUniformLocation(program, "uColor");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.53f, 0.81f, 0.92f, 1.0f); // sky blue
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(program);

        // Camera slowly circler around the cube
        float time = (float)glfwGetTime();
        float camera_x = 3.0f * sin(time * 0.5f);
        float camera_z = 3.0f * cos(time * 0.5f);

        glm::vec3 camera_position(camera_x, 1.5f, camera_z);
        glm::vec3 camera_target(0.0f, 0.0f, 0.0f);
        glm::vec3 world_up(0.0f, 1.0f, 0.0f);

        glm::mat4 model(1.0f); // identity
        glm::mat4 view = glm::lookAt(camera_position, camera_target, world_up);
        glm::mat4 projection = glm::perspective(glm::radians(60.0f), (float)width / height, 0.1f, 100.0f);

        glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(program, "uView"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));


        glBindVertexArray(vao);
        for (int face = 0; face < 6; face++) {
            glUniform3fv(color_location, 1, face_colors[face]);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(face * 6 * sizeof(unsigned int)));
        }

        glfwSwapBuffers(window);
    }

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &ebo);
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}