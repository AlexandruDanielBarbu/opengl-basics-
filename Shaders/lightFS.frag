#version 330 core

struct Material {
 sampler2D diffuse;
 sampler2D specular;
 float shininess;
};


struct Light {
 vec3 position;
 // vec3 direction;
 vec3 ambient;
 vec3 diffuse;
 vec3 specular;

 float constant;
 float linear;
 float quadratic;
};

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;

out vec4 FragColor;

uniform vec3 viewPos;
uniform Material material;
uniform Light light;

void main()
{
 // Point Light Settings
 float distance = length(light.position - FragPos);
 float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

 // Step 1 - Ambient
 vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoords));
 // Apply attenuation
 ambient *= attenuation;


 // Step 2 - Diffuse
 vec3 norm = normalize(Normal);
 vec3 lightDir = normalize(light.position - FragPos);  // changed back to point light
 
 float diff = max(dot(norm, lightDir), 0.0);
 vec3 diffuse = light.diffuse * (diff * vec3(texture(material.diffuse,TexCoords)));
 diffuse *= attenuation;


 // Step 3 - Specular
 vec3 viewDir = normalize(viewPos - FragPos);
 vec3 reflectionDir = reflect(-lightDir, norm);

 float spec = pow(max(dot(viewDir, reflectionDir), 0.0), material.shininess);
 vec3 specular = light.specular * (spec * vec3(texture(material.specular, TexCoords)));
 specular *= attenuation;


 vec3 rezult = ambient + diffuse + specular;
 FragColor = vec4(rezult, 1.0);
}
