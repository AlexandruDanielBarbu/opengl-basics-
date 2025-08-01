#version 330 core

in vec3 Normal;
in vec3 FragPos;

out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform float shinyValue;


void main()
{
 // Step 1 - Ambient
 float ambientStrength = 0.1;
 vec3 ambient = ambientStrength * lightColor;

 // Step 2 - Diffuse
 vec3 norm = normalize(Normal);
 vec3 lightDir = normalize(lightPos - FragPos);
 
 float diff = max(dot(norm, lightDir), 0.0);
 vec3 diffuse = diff * lightColor;

 // Step 3 - Specular
 float specularStrength = 0.5;

 vec3 viewDir = normalize(viewPos - FragPos);
 vec3 reflectionDir = reflect(-lightDir, norm);

 float spec = pow(max(dot(viewDir, reflectionDir), 0.0), shinyValue);
 vec3 specular = specularStrength * spec * lightColor;


 vec3 rezult = (ambient + diffuse + specular) * objectColor;
 FragColor = vec4(rezult, 1.0);
}
