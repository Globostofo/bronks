#version 460 core

out vec4 FragColor;

struct PointLight
{
	vec3 specular;
};

uniform PointLight light;

void main()
{
    FragColor = vec4(light.specular, 1.0);
}
