#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aUV;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uColor;
uniform vec2 uUVScale;

out vec3 vColor;
out vec2 vUV;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);

    // Darker at the bottom, brighter at the top
    float shade = mix(0.5, 1.0, aPosition.y + 0.5);
    vColor = uColor * shade;
    vUV = aUV * uUVScale;
}