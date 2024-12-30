#pragma once

#include <SDL/SDL.h>
#include <iostream>

#include "Shader.h"
#include "Model.h"
#include "Texture.h"

// Swap to these includes, but figure out why "Model" doesnt exist, despite ModelHandler including Model header
//#include "ModelHandler.h"
//#include "TextureHandler.h"

#include <GL/glew.h>

namespace EngineCore
{
	class ShaderHandler {

		std::shared_ptr<Shader> newShader;

	public:
		ShaderHandler();
		~ShaderHandler();
		
		void Render(std::weak_ptr<Model>, std::weak_ptr<Texture>, glm::mat4, glm::mat4, glm::mat4);
	};
}
