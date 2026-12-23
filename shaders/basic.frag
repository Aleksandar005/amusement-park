#version 330 core

in vec3 vColor;
in vec2 vUV;
in vec3 vNormal;
in vec3 vWorldPosition;
out vec4 fragColor;

uniform sampler2D uImage;
uniform bool uTextured;
uniform vec3 uCameraPosition;
uniform vec3 uAmbientColor;
uniform vec3 uSunColor; // sun during the day, moon at night
uniform vec3 uSunDirection; // from the surface to the sun

const float diffuseStrength = 0.7;
const float specularStrength = 0.3;
const float shininess = 32.0;

void main() {
    vec3 color = vColor;
    if (uTextured) {
        color *= texture(uImage, vUV).rgb;
    }

    vec3 N = normalize(vNormal);
    vec3 L = normalize(uSunDirection);
    vec3 V = normalize(uCameraPosition - vWorldPosition);

    // Diffuse: stronger when the surface faces the sun
    float diffuse = max(dot(N, L), 0.0);

    // Specular: strong when the reflected light goes into the camera
    float specular = 0.0;
    if (diffuse > 0.0) {
        vec3 R = reflect(-L, N);
        specular = pow(max(dot(R, V), 0.0), shininess);
    }

    vec3 light = uAmbientColor + uSunColor * diffuseStrength * diffuse;
    vec3 highlight = uSunColor * specularStrength * specular;

    fragColor = vec4(color * light + highlight, 1.0);
}