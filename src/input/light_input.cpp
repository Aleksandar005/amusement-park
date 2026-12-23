#include "light_input.h"

void handle_light_input(GLFWwindow* window, Lighting& lighting) {
    static bool n_was_pressed = false;

    // React only when the key goes down, not while it is held
    bool n_pressed = glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS;
    if (n_pressed && !n_was_pressed) {
        lighting.toggle_night();
    }
    n_was_pressed = n_pressed;
}