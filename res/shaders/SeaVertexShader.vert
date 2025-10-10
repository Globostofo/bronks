#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

out vec3 fragPos;
out vec3 normal;
out vec2 texCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float time;

void main()
{
    vec2 p = aPosition.xz * 2.0;

    float A1 = 0.16;
    float A2 = 0.1;
    vec2 k1 = vec2(1.0, 0.3) * 6.0;
    vec2 k2 = vec2(-0.5, 1.0) * 8.0;
    float Q1 = 0.4;
    float Q2 = 0.3;

    float theta1 = dot(k1, p) + time * 0.8 + 0.0;
    float theta2 = dot(k2, p) + time * 1.2 + 1.5;
    
    float c1 = cos(theta1);
    float s1 = sin(theta1);
    float c2 = cos(theta2);
    float s2 = sin(theta2);

    float QA1 = Q1 * A1;
    float QA2 = Q2 * A2;
    vec2 offset =
        k1 * QA1 * c1 / length(k1) +
        k2 * QA2 * c2 / length(k2);

    float y = A1 * s1 + A2 * s2;

    float dx = A1 * k1.x * c1 + A2 * k2.x * c2;
    float dz = A1 * k1.y * c1 + A2 * k2.y * c2;

    gl_Position = projection * view * model * vec4(aPosition.x + offset.x, y, aPosition.z + offset.y, 1.0);
    fragPos = vec3(model * vec4(aPosition.x + offset.x, y, aPosition.z + offset.y, 1.0));
    normal = normalize(vec3(-dx, 1.0, -dz));
    texCoords = aTexCoords;
}
