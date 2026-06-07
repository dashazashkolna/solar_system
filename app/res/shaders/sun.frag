#version 330 core
in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D texture_diffuse;
uniform float time;

void main() {
    vec4 texColor = texture(texture_diffuse, TexCoords);

    float pulse1 = 0.85 + 0.2 * sin(time * 2.8);
    float pulse2 = 0.9 + 0.1 * sin(time * 5.3);
    float finalPulse = (pulse1 + pulse2) / 2.0;

    vec3 glowColor = vec3(1.0, 0.65, 0.25);

    float glowIntensity = 0.5;

    vec3 result = texColor.rgb * finalPulse + glowColor * glowIntensity;

    result = min(result, vec3(1.2));
    FragColor = vec4(result, 1.0);
}