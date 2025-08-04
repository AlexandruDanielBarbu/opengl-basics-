#version 330 core

struct Material {
 vec3 ambient;
 vec3 diffuse;
 vec3 specular;
 float shininess;
};

uniform Material material;

struct Light {
 vec3 position;
 vec3 ambient;
 vec3 diffuse;
 vec3 specular;
};

uniform Light light;

in vec3 Normal;
in vec3 FragPos;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 viewPos;


void main()
{
 // Step 1 - Ambient
 vec3 ambient = light.ambient * material.ambient;

 // Step 2 - Diffuse
 vec3 norm = normalize(Normal);
 vec3 lightDir = normalize(lightPos - FragPos);
 
 float diff = max(dot(norm, lightDir), 0.0);
 vec3 diffuse = light.diffuse * (diff * material.diffuse);

 // Step 3 - Specular
 vec3 viewDir = normalize(viewPos - FragPos);
 vec3 reflectionDir = reflect(-lightDir, norm);

 float spec = pow(max(dot(viewDir, reflectionDir), 0.0), material.shininess);
 vec3 specular = light.specular * (spec * material.specular);


 vec3 rezult = ambient + diffuse + specular;
 FragColor = vec4(rezult, 1.0);
}
