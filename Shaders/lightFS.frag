#version 330 core

out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightColor;

void main()
{
 float ambientStrength = 0.1;
 vec3 ambient = ambientStrength * lightColor;

 vec3 rezult = ambient * objectColor;
 FragColor = vec4(rezult, 1.0);
}
