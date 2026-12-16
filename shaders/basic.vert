#version 330 core

layout (location = 0) in vec3 aPosition;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uColor;

out vec3 vColor;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);

    // Darker at the bottom, brighter at the top
    float shade = mix(0.5, 1.0, aPosition.y + 0.5);
    vColor = uColor * shade;
}