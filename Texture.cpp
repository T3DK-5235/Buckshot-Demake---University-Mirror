
#define STB_IMAGE_IMPLEMENTATION
#include "STB/stb_image.h"

#include <SDL/SDL.h>
#include <iostream>

#include <GL/glew.h>

#include "Texture.h"

namespace EngineCore
{

	// Initialize width, height, and ID to 0 when calling constructor
	Texture::Texture(const char* filePath) : width(0), height(0), textureID(0)
	{
		

		textureData = stbi_load(filePath, &width, &height, NULL, 4);

		if (!textureData)
		{
			throw std::runtime_error("Check texture path is correct");
		}

		
		
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		//Passes in a reference to texture ID so any changes made will be made to the original version of this var, rather than a copy
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, textureData);
		//Above line sent data to gpu, so it isnt needed locally

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR); //GL_LINEAR
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); //GL_LINEAR

		free(textureData);

		glGenerateMipmap(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, 0);
		
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}

	Texture::~Texture() 
	{
		glDeleteTextures(1, &textureID);
	}
}