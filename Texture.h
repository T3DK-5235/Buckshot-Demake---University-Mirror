#pragma once


#define STB_IMAGE_IMPLEMENTATION
#include "STB/stb_image.h"

#include <SDL/SDL.h>
#include <iostream>
#include <GL/glew.h>

namespace EngineCore
{
	class Texture
	{
		int width;
		int height;
		int nrChannels;
		unsigned int textureID;
		unsigned char* data;

	public:
		Texture(std::string filePath);

		GLuint getTextureID() const { return textureID; }

	};
}