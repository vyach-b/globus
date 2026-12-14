#version 330 core

out vec4 FragColor;
uniform vec3 color;

void main() {
    vec2 c = gl_PointCoord - vec2(0.5);
    if (dot(c, c) > 0.25) discard;
    FragColor = vec4(color, 1.0);
}