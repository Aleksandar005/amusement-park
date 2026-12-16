#version 330 core

layout (location = 0) in vec3 aPosition;

void main() {
    // Temporary: shift x and y by depth so we can see the top and right side
    float x = aPosition.x - aPosition.z * 0.3;
    float y = aPosition.y - aPosition.z * 0.3;
    gl_Position = vec4(x, y, -aPosition.z, 1.0);
}