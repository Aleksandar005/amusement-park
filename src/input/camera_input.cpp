#include "camera_input.h"

static const float ROTATE_SPEED = 60.0f; // degrees per second
static const float MOVE_SPEED = 4.0f;    // units per second
static const float MOUSE_SPEED = 0.3f;   // degrees per pixel
static const float ZOOM_SPEED = 0.5f;    // units per wheel step

static float scroll_amount = 0.0f; // filled by GLFW when the wheel moves

static void on_scroll(GLFWwindow* window, double x_offset, double y_offset) {
    scroll_amount += (float)y_offset;
}

static bool is_pressed(GLFWwindow* window, int key) {
    return glfwGetKey(window, key) == GLFW_PRESS;
}

// Arrows: turn around the carousel
static void rotate_with_arrows(GLFWwindow* window, Camera& camera, float delta_time) {
    float step = ROTATE_SPEED * delta_time;

    if (is_pressed(window, GLFW_KEY_LEFT))  camera.rotate(-step, 0.0f);
    if (is_pressed(window, GLFW_KEY_RIGHT)) camera.rotate(step, 0.0f);
    if (is_pressed(window, GLFW_KEY_UP))    camera.rotate(0.0f, step);
    if (is_pressed(window, GLFW_KEY_DOWN))  camera.rotate(0.0f, -step);
}

// WASD: move along the ground, Q and E: down and up
static void move_with_keys(GLFWwindow* window, Camera& camera, float delta_time) {
    float step = MOVE_SPEED * delta_time;

    if (is_pressed(window, GLFW_KEY_W)) camera.move(step, 0.0f, 0.0f);
    if (is_pressed(window, GLFW_KEY_S)) camera.move(-step, 0.0f, 0.0f);
    if (is_pressed(window, GLFW_KEY_D)) camera.move(0.0f, step, 0.0f);
    if (is_pressed(window, GLFW_KEY_A)) camera.move(0.0f, -step, 0.0f);
    if (is_pressed(window, GLFW_KEY_E)) camera.move(0.0f, 0.0f, step);
    if (is_pressed(window, GLFW_KEY_Q)) camera.move(0.0f, 0.0f, -step);
}

// Left button drag: turn around the carousel
static void rotate_with_mouse(GLFWwindow* window, Camera& camera) {
    static double last_x = 0.0;
    static double last_y = 0.0;

    double x, y;
    glfwGetCursorPos(window, &x, &y);

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        float dx = (float)(x - last_x);
        float dy = (float)(y - last_y);
        camera.rotate(-dx * MOUSE_SPEED, dy * MOUSE_SPEED);
    }

    last_x = x;
    last_y = y;
}

static void zoom_with_wheel(Camera& camera) {
    camera.zoom(scroll_amount * ZOOM_SPEED);
    scroll_amount = 0.0f;
}

// Keys 1-4: yaw, pitch and distance of the prepared views
static void choose_view(GLFWwindow* window, Camera& camera) {
    if (is_pressed(window, GLFW_KEY_1)) camera.go_to(0.0f, 20.0f, 9.0f);    // front
    if (is_pressed(window, GLFW_KEY_2)) camera.go_to(90.0f, 5.0f, 5.5f);    // close, seat height
    if (is_pressed(window, GLFW_KEY_3)) camera.go_to(180.0f, 80.0f, 11.0f); // from above
    if (is_pressed(window, GLFW_KEY_4)) camera.go_to(200.0f, 35.0f, 15.0f); // far away
}

void init_camera_input(GLFWwindow* window) {
    glfwSetScrollCallback(window, on_scroll);
}

void handle_camera_input(GLFWwindow* window, Camera& camera, float delta_time) {
    rotate_with_arrows(window, camera, delta_time);
    move_with_keys(window, camera, delta_time);
    rotate_with_mouse(window, camera);
    zoom_with_wheel(camera);
    choose_view(window, camera);
}