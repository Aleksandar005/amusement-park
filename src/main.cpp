#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>
#include "graphics/shader.h"
#include "graphics/mesh.h"
#include "graphics/camera.h"
#include "input/camera_input.h"
#include "input/light_input.h"
#include "scene/benches.h"
#include "scene/carousel.h"
#include "scene/fence.h"
#include "scene/ground.h"
#include "scene/lighting.h"
#include "scene/spotlights.h"
#include "scene/street_lamps.h"

static void on_glfw_error(int code, const char* message) {
    printf("GLFW error %d: %s\n", code, message);
}

// Opens the window and loads OpenGL, returns NULL if something fails
static GLFWwindow* create_window() {
    glfwSetErrorCallback(on_glfw_error);

    if (!glfwInit()) {
        return NULL;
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
        return NULL;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        printf("Failed to load OpenGL 3.3\n");
        glfwTerminate();
        return NULL;
    }

    glfwSwapInterval(1);

    return window;
}

int main() {
    GLFWwindow* window = create_window();
    if (!window) {
        return 1;
    }

    init_camera_input(window);

    Shader shader("basic.vert", "basic.frag");
    Mesh cube;
    cube.create_cube();
    Camera camera;

    Lighting lighting;
    Spotlights spotlights;
    Ground ground;
    Fence fence;
    Benches benches;
    StreetLamps street_lamps;
    Carousel carousel(glm::vec3(0.0f, -0.5f, 0.0f));
    float last_time = (float)glfwGetTime();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        float time = (float)glfwGetTime();
        float delta_time = time - last_time;
        last_time = time;

        // Update
        handle_camera_input(window, camera, delta_time);
        handle_light_input(window, lighting, spotlights);
        lighting.update(delta_time);
        camera.update(delta_time);
        carousel.update(delta_time);

        // Draw
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glm::vec3 sky = lighting.sky_color();
        glClearColor(sky.r, sky.g, sky.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.set_mat4("uView", camera.view_matrix());
        shader.set_mat4("uProjection", camera.projection_matrix((float)width / height));
        shader.set_vec3("uCameraPosition", camera.position());
        lighting.send_to(shader);
        carousel.send_lamps_to(shader);
        spotlights.send_to(shader);
        street_lamps.send_to(shader, lighting.street_lamp_color());

        ground.draw(shader, cube);
        fence.draw(shader, cube);
        benches.draw(shader, cube);
        street_lamps.draw(shader, cube, lighting.street_lamp_color());
        carousel.draw(shader, cube);
        spotlights.draw(shader, cube);

        glfwSwapBuffers(window);
    }

    carousel.destroy();
    benches.destroy();
    ground.destroy();
    cube.destroy();
    shader.destroy();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}