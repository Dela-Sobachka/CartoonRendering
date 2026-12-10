#version 330 core
in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform vec3 ambientColor;
uniform vec3 materialColor;
uniform vec3 viewPos;
uniform sampler2D diffuseTexture;
uniform bool hasTexture;
uniform int levels;

void main() {
    vec3 baseColor = materialColor;
    if (hasTexture) {
        baseColor *= texture(diffuseTexture, TexCoord).rgb;
    }

    vec3 n = normalize(Normal);
    vec3 l = normalize(-lightDirection);
    vec3 v = normalize(viewPos - FragPos);

    // Half-Lambert (0..1) для мягкого и предсказуемого распределения теней по форме модели
    float ndotl = dot(n, l) * 0.5 + 0.5;

    // Квантование яркости на заданное число дискретных ступеней (levels)
    float bands = float(max(levels, 2));
    float toon = floor(ndotl * bands) / (bands - 1.0);
    toon = clamp(toon, 0.0, 1.0);

    // Ступенчатый мультяшный блик (Toon Specular)
    vec3 h = normalize(l + v);
    float specAngle = max(dot(n, h), 0.0);
    float specular = step(0.96, pow(specAngle, 32.0)) * 0.25;

    // Тонкий контровой свет по краю силуэта (Toon Rim)
    float rimDot = 1.0 - max(dot(v, n), 0.0);
    float rim = step(0.75, rimDot) * step(0.2, dot(n, l)) * 0.15;

    vec3 lighting = ambientColor + lightColor * toon * (1.0 - ambientColor);
    vec3 finalColor = baseColor * lighting + lightColor * (specular + rim);

    FragColor = vec4(finalColor, 1.0);
}