#include <SDL/SDL.h>
#include <iostream>

#include <GL/glew.h>

#include "TextureHandler.h"

namespace EngineCore 
{
	TextureHandler::~TextureHandler() {};
	TextureHandler::TextureHandler() {};

	void TextureHandler::CreateTexture(const char* filePath)
	{
		//filepath swaps from std string to const char pointer automatically
		std::shared_ptr<Texture> newTexture = std::make_shared<Texture>(filePath);

		textureList.emplace_back(newTexture);
	}
}


