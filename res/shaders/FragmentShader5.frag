#version 460 core

struct Material
{
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emission;
    float shininess;
};

struct DirectionalLight
{
    vec3 direction;

    vec3 ambiant;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight
{
    vec3 position;
    float constant;
    float linear;
    float quadratic;

    vec3 ambiant;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight
{
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;
    float constant;
    float linear;
    float quadratic;

    vec3 ambiant;
    vec3 diffuse;
    vec3 specular;
};

// layout(std430, binding = 1) buffer DirLightBuffer
// {
//     int nDir;
//     DirectionalLight dirLights[];
// };
// layout(std430, binding = 2) buffer PointLightBuffer
// {
//     int nPoint;
//     PointLight pointLights[];
// };
// layout(std430, binding = 3) buffer SpotLightBuffer
// {
//     int nSpot;
//     SpotLight spotLights[];
// };

in vec3 fragPos;
in vec3 normal;
in vec2 texCoords;

out vec4 FragColor;

uniform vec3 viewPosition;
uniform Material material;

uniform DirectionalLight dirLights[2];
uniform PointLight pointLights[2];
uniform SpotLight spotLights[2];

vec3 computeDirLight(DirectionalLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);

    vec3 ambiant = light.ambiant * vec3(texture(material.diffuse, texCoords));
    vec3 diffuse = light.diffuse * (max(dot(normal, lightDir), 0.0) * vec3(texture(material.diffuse, texCoords)));
    vec3 specular = light.specular * pow(max(dot(viewDir, reflect(-lightDir, normal)), 0.0), material.shininess) * vec3(texture(material.specular, texCoords));

    return ambiant + diffuse + specular;
}

vec3 computePointLight(PointLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float lightDist = length(light.position - fragPos);

    vec3 ambiant = light.ambiant * vec3(texture(material.diffuse, texCoords));
    vec3 diffuse = light.diffuse * (max(dot(normal, lightDir), 0.0) * vec3(texture(material.diffuse, texCoords)));
    vec3 specular = light.specular * (pow(max(dot(viewDir, reflect(-lightDir, normal)), 0.0), material.shininess) * vec3(texture(material.specular, texCoords)));
    float attenuation = 1.0 / (light.constant + light.linear * lightDist + light.quadratic * lightDist * lightDist);

    return (ambiant + diffuse + specular) * attenuation;
}

vec3 computeSpotLight(SpotLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float lightDist = length(light.position - fragPos);

    vec3 ambiant = light.ambiant * vec3(texture(material.diffuse, texCoords));
    vec3 diffuse = light.diffuse * (max(dot(normal, lightDir), 0.0) * vec3(texture(material.diffuse, texCoords)));
    vec3 specular = light.specular * (pow(max(dot(viewDir, reflect(-lightDir, normal)), 0.0), material.shininess) * vec3(texture(material.specular, texCoords)));
    float attenuation = 1.0 / (light.constant + light.linear * lightDist + light.quadratic * lightDist * lightDist);
    float intensity = clamp((dot(lightDir, normalize(-light.direction)) - light.outerCutOff) / (light.cutOff - light.outerCutOff), 0.0, 1.0);

    return (ambiant + diffuse + specular) * attenuation * intensity;
}

void main()
{
    if (texture(material.diffuse, texCoords).a == 0)
        discard;

    vec3 outputColor = vec3(0.0);

    vec3 norm = normalize(normal);
    vec3 viewDir = normalize(viewPosition - fragPos);

    for (int i=0; i<0; ++i)
        outputColor += computeDirLight(dirLights[i], norm, viewDir);
    
    for (int i=0; i<1; ++i)
        outputColor += computePointLight(pointLights[i], norm, viewDir);
    
    for (int i=0; i<0; ++i)
        outputColor += computeSpotLight(spotLights[i], norm, viewDir);

    // emission
    // outputColor += vec3(texture(material.emission, texCoords));

    FragColor = vec4(outputColor, 1.0);
}
