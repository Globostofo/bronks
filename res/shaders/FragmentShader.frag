#version 460 core

in vec3 color;
in vec2 texCoords;

out vec4 FragColor;

uniform sampler2D tex1;
uniform sampler2D tex2;

void main()
{
	FragColor = mix(texture(tex1, texCoords), texture(tex2, texCoords), 0.5) * vec4(color, 1.0f);
}
