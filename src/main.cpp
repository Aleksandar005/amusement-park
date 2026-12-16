#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>
#include <cmath>
#include "shader.h"
#include "mesh.h"
#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>

static void on_glfw_error(int code, const char* message) {
    printf("GLFW error %d: %s\n", code, message);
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

    Shader shader("basic.vert", "basic.frag");
    Mesh cube;
    cube.create_cube();
    Camera camera;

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

        // Camera slowly circles around the cube
        float time = (float)glfwGetTime();
        camera.position = glm::vec3(9.0f * sin(time * 0.2f), 4.0f, 9.0f * cos(time * 0.2f));

        shader.use();
        shader.set_mat4("uView", camera.view_matrix());
        shader.set_mat4("uProjection", camera.projection_matrix((float)width / height));

        glm::mat4 identity(1.0f);

        // Ground: the cube squashed into a wide, thin plate
        glm::mat4 ground = glm::translate(identity, glm::vec3(0.0f, -0.55f, 0.0f));
        ground = glm::scale(ground, glm::vec3(10.0f, 0.1f, 10.0f));
        shader.set_mat4("uModel", ground);
        shader.set_vec3("uColor", glm::vec3(0.3f, 0.7f, 0.3f));
        cube.draw();

        // Pillar in the middle: stretched up, then lifted so it stands on the ground
        glm::mat4 pillar = glm::translate(identity, glm::vec3(0.0f, 0.5f, 0.0f));
        pillar = glm::scale(pillar, glm::vec3(0.3f, 2.0f, 0.3f));
        shader.set_mat4("uModel", pillar);
        shader.set_vec3("uColor", glm::vec3(0.9f, 0.9f, 0.9f));
        cube.draw();

        // T * R: spins in place
        glm::mat4 spinning = glm::translate(identity, glm::vec3(3.5f, 0.0f, 3.5f));
        spinning = glm::rotate(spinning, time, glm::vec3(0.0f, 1.0f, 0.0f));
        shader.set_mat4("uModel", spinning);
        shader.set_vec3("uColor", glm::vec3(1.0f, 0.5f, 0.2f));
        cube.draw();

        // R * T: circles around the pillar
        glm::mat4 orbiting = glm::rotate(identity, time, glm::vec3(0.0f, 1.0f, 0.0f));
        orbiting = glm::translate(orbiting, glm::vec3(2.0f, 0.0f, 0.0f));
        orbiting = glm::scale(orbiting, glm::vec3(0.5f));
        shader.set_mat4("uModel", orbiting);
        shader.set_vec3("uColor", glm::vec3(0.9f, 0.2f, 0.2f));
        cube.draw();

        glfwSwapBuffers(window);
    }

    cube.destroy();
    shader.destroy();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}