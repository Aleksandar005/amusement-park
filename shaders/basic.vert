#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aUV;
layout (location = 2) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uColor;
uniform vec2 uUVScale;

out vec3 vColor;
out vec2 vUV;
out vec3 vNormal;
out vec3 vWorldPosition;

void main() {
    vec4 world_position = uModel * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * world_position;
    vWorldPosition = world_position.xyz;

    vColor = uColor;
    vUV = aUV * uUVScale;

    // Normala mora da se okrece sa objektom, a skaliranje ne sme da je pokvari
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
}