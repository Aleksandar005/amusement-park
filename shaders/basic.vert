#version 330 core

layout (location = 0) in vec3 aPosition;

uniform vec3 uCameraPosition;
uniform vec3 uCameraTarget;
uniform float uFocalLength;
uniform float uAspect;
uniform float uNear;
uniform float uFar;

// World point -> camera coordinates: x = right, y = up, z = depth (forward)
vec3 to_camera(vec3 point){
    vec3 forward = normalize(uCameraTarget - uCameraPosition);
    vec3 right = normalize(cross(forward, vec3(0.0, 1.0, 0.0)));
    vec3 up = cross(right, forward);
    vec3 v = point - uCameraPosition;

    return vec3(dot(v, right), dot(v, up), dot(v, forward));
}

void main() {
    vec3 p = to_camera(aPosition);
    float depth = p.z;

    float x = uFocalLength * p.x / uAspect;
    float y = uFocalLength * p.y;

    // After OpenGL divides by w: near -> -1, far -> 1
    float a = (uFar + uNear) / (uFar - uNear);
    float b = -2.0 * uFar * uNear / (uFar - uNear);
    float z = a * depth + b;

    // OpenGL divides x, y, z by w, so w = depth makes far thing smaller
    gl_Position = vec4(x, y, z, depth);
}