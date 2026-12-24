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

const int LAMP_COUNT = 8;
uniform vec3 uLampPositions[LAMP_COUNT];
uniform vec3 uLampColor; // black when the lamps are off
uniform bool uIsLamp; // true while drawing the lamps themselves

const int STREET_LAMP_COUNT = 4;
uniform vec3 uStreetLampPositions[STREET_LAMP_COUNT];
uniform vec3 uStreetLampColor; // black during the day

const int SPOT_COUNT = 4;
uniform vec3 uSpotPositions[SPOT_COUNT];
uniform vec3 uSpotDirections[SPOT_COUNT]; // where each spotlight looks
uniform vec3 uSpotColors[SPOT_COUNT]; // black when they are off
uniform vec3 uGlowColor; // for the glass of spotlights and street lamps

const float diffuseStrength = 0.7;
const float specularStrength = 0.3;
const float shininess = 32.0;
const float lampFalloff = 0.4; // bigger number, shorter reach
const float spotFalloff = 0.02;
const float spotInner = cos(radians(14.0)); // full light inside this angle
const float spotOuter = cos(radians(22.0)); // no light outside this angle

// Diffuse and specular part of one light, L goes from the surface to the light
vec3 light_from(vec3 L, vec3 lightColor, vec3 color) {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCameraPosition - vWorldPosition);

    // Diffuse: stronger when the surface faces the light
    float diffuse = max(dot(N, L), 0.0);

    // Specular: strong when the reflected light goes into the camera
    float specular = 0.0;
    if (diffuse > 0.0) {
        vec3 R = reflect(-L, N);
        specular = pow(max(dot(R, V), 0.0), shininess);
    }

    return lightColor * (color * diffuseStrength * diffuse + specularStrength * specular);
}

vec3 light_from_lamp(vec3 lampPosition, vec3 lampColor, vec3 color) {
    vec3 toLamp = lampPosition - vWorldPosition;
    float distance = length(toLamp);
    float attenuation = 1.0 / (1.0 + lampFalloff * distance * distance);

    return attenuation * light_from(normalize(toLamp), lampColor, color);
}

vec3 light_from_spot(int i, vec3 color) {
    vec3 toSpot = uSpotPositions[i] - vWorldPosition;
    float distance = length(toSpot);
    float attenuation = 1.0 / (1.0 + spotFalloff * distance * distance);
    vec3 L = normalize(toSpot);

    // Cosine of the angle between the middle of the beam and this pixel
    float angleCos = dot(-L, uSpotDirections[i]);
    float cone = smoothstep(spotOuter, spotInner, angleCos);

    return cone * attenuation * light_from(L, uSpotColors[i], color);
}

void main() {
    vec3 color = vColor;
    if (uTextured) {
        color *= texture(uImage, vUV).rgb;
    }

    vec3 result = color * uAmbientColor;
    result += light_from(normalize(uSunDirection), uSunColor, color);
    for (int i = 0; i < LAMP_COUNT; i++) {
        result += light_from_lamp(uLampPositions[i], uLampColor, color);
    }
    for (int i = 0; i < STREET_LAMP_COUNT; i++) {
        result += light_from_lamp(uStreetLampPositions[i], uStreetLampColor, color);
    }
    for (int i = 0; i < SPOT_COUNT; i++) {
        result += light_from_spot(i, color);
    }

    // A lamp is bright on its own, no matter where the light comes from
    if (uIsLamp) {
        result += uLampColor;
    }
    result += uGlowColor;

    fragColor = vec4(result, 1.0);
}
