#version 460 core

struct Material
{
	sampler2D diffuse;
	sampler2D specular;
	sampler2D emission;
	float shininess;
};

struct Light
{
	vec3 position;
	vec3 ambiant;
	vec3 diffuse;
	vec3 specular;
};

in vec3 fragPos;
in vec3 normal;
in vec2 texCoords;

out vec4 FragColor;

uniform Light light;
uniform vec3 viewPosition;
uniform Material material;

void main()
{
	vec3 ambiant = light.ambiant * vec3(texture(material.diffuse, texCoords));

	vec3 norm = normalize(normal);
	vec3 lightDir = normalize(light.position - fragPos);
	vec3 diffuse = light.diffuse * (max(dot(norm, lightDir), 0.0) * vec3(texture(material.diffuse, texCoords)));

	vec3 viewDir = normalize(viewPosition - fragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	vec3 specular = light.specular * (pow(max(dot(viewDir, reflectDir), 0.0), material.shininess) * vec3(texture(material.specular, texCoords)));

	vec3 emission = vec3(texture(material.emission, texCoords));

	FragColor = vec4(ambiant + diffuse + specular + emission, 1.0);
}
