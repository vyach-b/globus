#version 330 core

in vec3 vNormal;
in vec2 vTexCoord;

out vec4 FragColor;

uniform sampler2D earthTexture;
uniform bool useTexture;
uniform bool useLighting;
uniform vec3 lightDir;
uniform vec3 baseColor;

void main() {
    vec3 albedo = baseColor;
    if (useTexture) {
        albedo = texture(earthTexture, vTexCoord).rgb;
    }

    vec3 color = albedo;
    if (useLighting) {
        vec3 N = normalize(vNormal);
        vec3 L = normalize(lightDir);
        float diff = max(dot(N, L), 0.0);
        color = albedo * (0.15 + 0.85 * diff);
    }

    FragColor = vec4(color, 1.0);
}