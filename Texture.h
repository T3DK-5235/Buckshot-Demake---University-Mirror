#pragma once

namespace EngineCore
{
	class Texture
	{
		unsigned char* textureData;
		int width;
		int height;
		GLuint textureID;

	public:
		Texture();
		~Texture();

		Texture(const char* filePath);

		GLuint getTextureID() const { return textureID; }
	};
}
