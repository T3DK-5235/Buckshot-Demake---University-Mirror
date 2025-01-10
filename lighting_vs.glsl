#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;
out vec3 FragPos;
out vec3 Normal;

attribute vec3 inputNormals;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
	FragPos = vec3(model * vec4(aPos, 1.0));
	Normal = mat3(transpose(inverse(model))) * inputNormals; 
//	TexCoord = vec2(aTexCoord.x, aTexCoord.y);
//
//	gl_Position = projection * view * vec4(FragPos, 1.0f);
	
	TexCoord = vec2(aTexCoord.x, aTexCoord.y);

	gl_Position = projection * view * vec4(FragPos, 1.0f);
	//gl_Position = projection * view * model * vec4(aPos, 1.0f);
}