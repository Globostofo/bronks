#version 460 core

in vec3 fragPos;
in vec3 normal;

out vec4 FragColor;

uniform vec3 lightPosition;
uniform vec3 viewPosition;
uniform vec3 lightColor;
uniform vec3 objectColor;

void main()
{
	float ambiant = 0.1;

	vec3 norm = normalize(normal);
	vec3 lightDir = normalize(lightPosition - fragPos);
	float diffuse = max(dot(norm, lightDir), 0.0);

	vec3 viewDir = normalize(viewPosition - fragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	float specular = 0.5 * pow(max(dot(viewDir, reflectDir), 0.0), 32);

	FragColor = vec4((ambiant + diffuse + specular) * lightColor * objectColor, 1.0);
}
