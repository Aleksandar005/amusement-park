#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "graphics/shader.h"
#include "graphics/mesh.h"
#include "graphics/camera.h"
#include "scene/carousel.h"

static void on_glfw_error(int code, const char* message) {
    printf("GLFW error %d: %s\n", code, message);
}

static float scroll_amount = 0.0f; // filled by GLFW when the wheel moves

static void on_scroll(GLFWwindow* window, double x_offset, double y_offset) {
    scroll_amount += (float)y_offset;
}

static void move_camera_with_mouse(GLFWwindow* window, Camera& camera) {
    static double last_x = 0.0;
    static double last_y = 0.0;

    double x, y;
    glfwGetCursorPos(window, &x, &y);

    // Drag with the left button to look around
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        float dx = (float)(x - last_x);
        float dy = (float)(y - last_y);
        camera.rotate(-dx * 0.3f, dy * 0.3f); // 0.3 degrees per pixel
    }

    last_x = x;
    last_y = y;

    camera.zoom(scroll_amount * 0.5f);
    scroll_amount = 0.0f;
}

static void move_camera(GLFWwindow* window, Camera& camera, float delta_time) {
    float step = 60.0f * delta_time; // 60 degrees per second

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        camera.rotate(-step, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        camera.rotate(step, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        camera.rotate(0.0f, step);
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        camera.rotate(0.0f, -step);
    }

    float move_step = 4.0f * delta_time; // 4 units per second

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.move(move_step, 0.0f, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.move(-move_step, 0.0f, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.move(0.0f, move_step, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.move(0.0f, -move_step, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        camera.move(0.0f, 0.0f, move_step);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        camera.move(0.0f, 0.0f, -move_step);
    }
}

static void choose_view(GLFWwindow* window, Camera& camera) {
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
        camera.go_to(0.0f, 20.0f, 9.0f); // front
    }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        camera.go_to(90.0f, 5.0f, 5.5f); // close, seat height
    }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
        camera.go_to(180.0f, 80.0f, 11.0f); // from above
    }
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) {
        camera.go_to(225.0f, 35.0f, 15.0f); // far away
    }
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
    glfwSetScrollCallback(window, on_scroll);

    Shader shader("basic.vert", "basic.frag");
    Mesh cube;
    cube.create_cube();
    Camera camera;

    Carousel carousel(glm::vec3(0.0f, -0.5f, 0.0f));
    float last_time = (float)glfwGetTime();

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

        float time = (float)glfwGetTime();
        float delta_time = time - last_time;
        last_time = time;

        carousel.update(delta_time);

        move_camera(window, camera, delta_time);
        move_camera_with_mouse(window, camera);
        choose_view(window, camera);
        camera.update(delta_time);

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

        carousel.draw(shader, cube);

        glfwSwapBuffers(window);
    }

    cube.destroy();
    shader.destroy();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}