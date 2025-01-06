
#include "ObjectHandler.h"


namespace EngineCore
{
	ObjectHandler::ObjectHandler() {}

	ObjectHandler::~ObjectHandler() {}

	/*Shader currentShader("vertex.glsl", "fragment.glsl");*/

	//Not in header due to issues with linker trying to define stbi multiple times if it is.
	std::shared_ptr<Texture> localTexture;

	float previousRotation = 0.0f;

	void ObjectHandler::CreateObject(std::string texture_FilePath, std::string model_FilePath, glm::vec3 startPos)
	{
		localModel = std::make_shared<Model>(model_FilePath);
		localTexture = std::make_shared<Texture>(texture_FilePath);

		modelID = localModel->getModelID();
		std::cout << "texture ID used" << localTexture->getTextureID() << std::endl;
		textureID = localTexture->getTextureID();

		model = glm::mat4(1.0f);
		model = glm::translate(model, startPos);
	}

	void ObjectHandler::MoveObject(glm::vec3 newPos)
	{
		//model = glm::translate(model, pos);
		// Input wanted coords, stop if wanted coords = current coords? Unsure how to stop moving :(
		model = glm::mat4(1.0f);
		//newPos.x = 1.0f;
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

	void ObjectHandler::RenderObject(glm::mat4 projection, glm::mat4 view)
	{
		Shader currentShader("vertex.glsl", "fragment.glsl");
		
		currentShader.use();

		currentShader.setInt("texture", 0);

		currentShader.setMat4("projection", projection);
		currentShader.setMat4("view", view);

		//unsigned int modelID = localModel->getModelID();
		//std::cout << "texture ID used" << localTexture->getTextureID() << std::endl;
		//int textureID = localTexture->getTextureID();

		/*glm::mat4 model = glm::mat4(1.0f);*/
		// Move the model to the position of the coordinates given further up
		//glm::vec3 pos = glm::vec3(-1.3f, 1.0f, -1.5f);

		// Rotate each successive model by 20f times the number of loops
		float angle = 1.0f * 0;
		model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
		// Send the tweaked model values to the shader
		currentShader.setMat4("model", model);
		glUseProgram(0);

		currentShader.use();

		//std::cout << "texture ID used " << textureID << std::endl;
		currentShader.Render(modelID, textureID);
		glUseProgram(0);
		

	}
}