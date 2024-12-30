#pragma once
#include <memory>
#include <vector>

#include "Texture.h"

namespace EngineCore 
{
	class TextureHandler
	{
		std::vector<std::shared_ptr<Texture> > textureList;

	public:
		TextureHandler();
		~TextureHandler();

		void CreateTexture(const char*);

		std::weak_ptr<Texture> GetTexture(int i) { return textureList[i]; }
	};
}
