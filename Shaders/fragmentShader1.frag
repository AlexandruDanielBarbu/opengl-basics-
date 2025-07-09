#version 330 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FragColor;

uniform sampler2D ourTexture;
uniform sampler2D ourTexture2;

void main()
{
 FragColor = mix(texture(ourTexture, texCoord), texture(ourTexture2, texCoord), 0.2);
}
