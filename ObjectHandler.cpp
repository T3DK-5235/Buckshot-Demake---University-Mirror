#include "ObjectHandler.h"

namespace EngineCore
{
	ObjectHandler::ObjectHandler() {}

	ObjectHandler::~ObjectHandler() {}

	//Not in header due to issues with linker trying to define stbi multiple times if it is.
	std::shared_ptr<Texture> localTexture;

	void ObjectHandler::CreateObject(std::string texture_FilePath, std::string model_FilePath, glm::vec3 startPos)
	{
		localModel = std::make_shared<Model>(model_FilePath);
		localTexture = std::make_shared<Texture>(texture_FilePath);

		modelID = localModel->getModelID();
		textureID = localTexture->getTextureID();

		MoveObject(startPos);
	}

	void ObjectHandler::MoveObject(glm::vec3 newPos)
	{
		// Resets object to initial position
		model = glm::mat4(1.0f);
		// Pass in absolute coordinates (Not relative to existing position) for movement to that position
		model = glm::translate(model, newPos);
	}

	void ObjectHandler::RotateObject(float newAngle, char rotationAxis)
	{
		glm::vec3 vec3RotationAxis = glm::vec3(0.0f, 0.0f, 0.0f);
		
		switch (rotationAxis)
		{
		case 'x':
			vec3RotationAxis = glm::vec3(1.0f, 0.0f, 0.0f);
			break;
		case 'y':
			vec3RotationAxis = glm::vec3(0.0f, 1.0f, 0.0f);
			break;
		case 'z':
			vec3RotationAxis = glm::vec3(0.0f, 0.0f, 1.0f);
			break;
		}

		// No reason to rotate the same amount as before immediately
		// This prevents constant rotation every frame
		if (newAngle != previousRotation) {
			model = glm::rotate(model, glm::radians(newAngle), vec3RotationAxis);
			previousRotation = newAngle;
		}

	}

	void ObjectHandler::RenderObject(glm::mat4 projection, glm::mat4 view, bool lightEmitter)
	{
		// Default Shader
		// Shader currentShader("vertex.glsl", "fragment.glsl");
		
		// If this object recieves light but does not emit it.
		if (lightEmitter == false)
		{
			Shader currentShader("lighting_vs.glsl", "lighting_fs.glsl");
			//Shader currentShader("vertex.glsl", "fragment.glsl");
			currentShader.use();

			// Send the tweaked values to the shader
			currentShader.setInt("texture", 0);

			currentShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
			currentShader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
			currentShader.setVec3("lightPos", glm::vec3(0.0f, 0.0f, 0.0f));
			currentShader.setVec3("viewPos", viewPos);

			currentShader.setMat4("projection", projection);
			currentShader.setMat4("view", view);
			currentShader.setMat4("model", model);

			currentShader.Render(modelID, textureID);

			glUseProgram(0);
		}
		else 
		{
			Shader currentShader("lightsource_vs.glsl", "lightsource_fs.glsl");

			currentShader.use();

			// Send the tweaked values to the shader
			currentShader.setInt("texture", 0);

			currentShader.setMat4("projection", projection);
			currentShader.setMat4("view", view);
			currentShader.setMat4("model", model);

			currentShader.Render(modelID, textureID);

			glUseProgram(0);
		}
		
		
		
	}

	void ObjectHandler::UpdateCameraPosition(glm::vec3 cameraPosition)
	{
		viewPos = cameraPosition;
	}
}