#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// texture samplers
uniform sampler2D texture;

void main()
{
	vec4 textureColour = texture2D(texture, TexCoord);
	FragColor = textureColour;
}