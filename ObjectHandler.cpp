#include "ObjectHandler.h"

namespace EngineCore
{
	ObjectHandler::ObjectHandler() 
	{
		glm::mat4 model = glm::mat4(1.0f);

		unsigned int modelID = 0;
		int textureID = 0;

		previousRotation = 0.0f;
		previousRotationAxis = glm::vec3(0.0f, 0.0f, 0.0f);
		viewPos = glm::vec3(0.0f, 0.0f, 0.0f);
	}

	ObjectHandler::~ObjectHandler() {}

	//Not in header due to issues with linker trying to define stbi multiple times if it is.
	std::shared_ptr<Texture> localTexture;

	void ObjectHandler::CreateObject(std::string texture_FilePath, std::string model_FilePath, glm::vec3 startPos)
	{
		localModel = std::make_shared<Model>(model_FilePath);
		localTexture = std::make_shared<Texture>(texture_FilePath);

		modelID = localModel->getModelID();
		textureID = localTexture->getTextureID();

		// Constructs both shaders to give objects the potential to switch between the two shaders
		lightrecievingShader = std::make_shared<Shader>("lighting_vs.glsl", "lighting_fs.glsl");
		lightsourceShader = std::make_shared<Shader>("lightsource_vs.glsl", "lightsource_fs.glsl");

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
			//Shader currentShader("lighting_vs.glsl", "lighting_fs.glsl");

			lightrecievingShader->use();

			// Send the tweaked values to the shader
			lightrecievingShader->setInt("texture", 0);

			lightrecievingShader->setVec3("objectColor", 1.0f, 0.5f, 0.31f);
			lightrecievingShader->setVec3("lightColor", 1.0f, 1.0f, 1.0f);
			lightrecievingShader->setVec3("lightPos", glm::vec3(0.0f, 0.0f, 0.0f));
			lightrecievingShader->setVec3("viewPos", viewPos);

			lightrecievingShader->setMat4("projection", projection);
			lightrecievingShader->setMat4("view", view);
			lightrecievingShader->setMat4("model", model);

			lightrecievingShader->Render(modelID, textureID);

			glUseProgram(0);
		}
		else 
		{
			// This shader is solely used for lighting elements in the scene
			//Shader currentShader("lightsource_vs.glsl", "lightsource_fs.glsl");

			lightsourceShader->use();

			// Send the tweaked values to the shader
			lightsourceShader->setInt("texture", 0);

			lightsourceShader->setMat4("projection", projection);
			lightsourceShader->setMat4("view", view);
			lightsourceShader->setMat4("model", model);

			lightsourceShader->Render(modelID, textureID);

			glUseProgram(0);
		}
		
		
		
	}

	void ObjectHandler::UpdateCameraPosition(glm::vec3 cameraPosition)
	{
		viewPos = cameraPosition;
	}
}