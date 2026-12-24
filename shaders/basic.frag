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
uniform vec3 uSunColor;
uniform vec3 uSunDirection; // smer ka suncu

const int LAMP_COUNT = 8;
uniform vec3 uLampPositions[LAMP_COUNT];
uniform vec3 uLampColor; // crna = ugasene
uniform bool uIsLamp;

const int STREET_LAMP_COUNT = 4;
uniform vec3 uStreetLampPositions[STREET_LAMP_COUNT];
uniform vec3 uStreetLampColor; // crna = ugasene

const int SPOT_COUNT = 4;
uniform vec3 uSpotPositions[SPOT_COUNT];
uniform vec3 uSpotDirections[SPOT_COUNT];
uniform vec3 uSpotColors[SPOT_COUNT]; // crna = ugaseni
uniform vec3 uGlowColor;

const float diffuseStrength = 0.7;
const float specularStrength = 0.3;
const float shininess = 32.0;
const float lampFalloff = 0.4; // sto veci broj, to kraci domet
const float spotFalloff = 0.02;
const float spotInner = cos(radians(14.0)); // do ovog ugla sija najjace
const float spotOuter = cos(radians(22.0)); // preko ovog ugla ne sija

// Difuzno + spekularno za jedno svetlo, L je smer ka svetlu
vec3 light_from(vec3 L, vec3 lightColor, vec3 color) {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCameraPosition - vWorldPosition);

    float diffuse = max(dot(N, L), 0.0);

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

    // Kosinus ugla od sredine snopa do ovog piksela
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

    if (uIsLamp) {
        result += uLampColor;
    }
    result += uGlowColor;

    fragColor = vec4(result, 1.0);
}
