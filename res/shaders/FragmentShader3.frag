#version 460 core

out vec4 FragColor;

struct Light
{
	vec3 specular;
};

uniform Light light;

void main()
{
    FragColor = vec4(light.specular, 1.0);
}
