#version 330 core

in vec3 vColor;
in vec2 vUV;
out vec4 fragColor;

uniform sampler2D uImage;
uniform bool uTextured;

void main() {
    vec3 color = vColor;
    if (uTextured) {
        color *= texture(uImage, vUV).rgb;
    }

    fragColor = vec4(color, 1.0);
}