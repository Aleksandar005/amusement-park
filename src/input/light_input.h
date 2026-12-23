#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "scene/lighting.h"
#include "scene/spotlights.h"

void handle_light_input(GLFWwindow* window, Lighting& lighting, Spotlights& spotlights);