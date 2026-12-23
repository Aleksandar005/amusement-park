#include "light_input.h"

// True only in the frame when the key goes down, not while it is held
static bool just_pressed(GLFWwindow* window, int key, bool& was_pressed) {
    bool pressed = glfwGetKey(window, key) == GLFW_PRESS;
    bool result = pressed && !was_pressed;
    was_pressed = pressed;
    return result;
}

void handle_light_input(GLFWwindow* window, Lighting& lighting, Spotlights& spotlights) {
    static bool n_was_pressed = false;
    static bool l_was_pressed = false;
    static bool r_was_pressed = false;

    if (just_pressed(window, GLFW_KEY_N, n_was_pressed)) lighting.toggle_night();
    if (just_pressed(window, GLFW_KEY_L, l_was_pressed)) lighting.toggle_lamps();
    if (just_pressed(window, GLFW_KEY_R, r_was_pressed)) spotlights.toggle();
}