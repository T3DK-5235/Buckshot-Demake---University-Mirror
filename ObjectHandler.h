#pragma once

#include "Model.h"
#include "Shader.h"
#include "Texture.h"

#include <memory>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace EngineCore
{
	class ObjectHandler
	{
		std::shared_ptr<Model> localModel;
		std::shared_ptr<Texture> localTexture;

	public:
		ObjectHandler();
		~ObjectHandler();

		void CreateObject(std::string texture_FilePath, std::string model_FilePath);

		void RenderObject(glm::mat4 projection, glm::mat4 view);

	};
}