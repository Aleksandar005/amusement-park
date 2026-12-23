#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "graphics/camera.h"

void init_camera_input(GLFWwindow* window);
void handle_camera_input(GLFWwindow* window, Camera& camera, float delta_time);