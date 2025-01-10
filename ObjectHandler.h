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
		glm::mat4 model;

		unsigned int modelID;
		int textureID;

		float previousRotation = 0.0f;
		glm::vec3 previousRotationAxis = glm::vec3(0.0f, 0.0f, 0.0f);
		glm::vec3 viewPos = glm::vec3(0.0f, 0.0f, 0.0f);

		std::shared_ptr<Shader> lightrecievingShader;
		std::shared_ptr<Shader> lightsourceShader;

	public:
		ObjectHandler();
		~ObjectHandler();

		void CreateObject(std::string texture_FilePath, std::string model_FilePath, glm::vec3 startPos);

		void MoveObject(glm::vec3 pos);

		void RotateObject(float newAngle, char rotationAxis);

		void RenderObject(glm::mat4 projection, glm::mat4 view, bool lightEmitter);

		void UpdateCameraPosition(glm::vec3 cameraPosition);

	};
}