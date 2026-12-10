#version 330 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float outlineWidth;

void main() {
    vec4 clipPos = projection * view * model * vec4(aPosition, 1.0);
    mat3 normalMatrix = mat3(transpose(inverse(view * model)));
    vec3 viewNormal = normalize(normalMatrix * aNormal);
    vec2 clipNormal = normalize((projection * vec4(viewNormal, 0.0)).xy);

    // Смещение в NDC с компенсацией перспективы (clipPos.w)
    clipPos.xy += clipNormal * outlineWidth * clipPos.w;
    gl_Position = clipPos;
}