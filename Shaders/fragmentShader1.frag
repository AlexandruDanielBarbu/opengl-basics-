#version 330 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FragColor;

uniform sampler2D ourTexture;
uniform sampler2D ourTexture2;
uniform float mix_val;

void main()
{
 FragColor = mix(texture(ourTexture, texCoord), texture(ourTexture2, vec2(texCoord.x / 2.0, -texCoord.y / 2.0)), mix_val);
}
