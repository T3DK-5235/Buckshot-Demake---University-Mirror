

#include "ObjectHandler.h"


namespace EngineCore
{
	ObjectHandler::ObjectHandler() {}

	ObjectHandler::~ObjectHandler() {}

	Shader currentShader("vertex.glsl", "fragment.glsl");

	void ObjectHandler::CreateObject(std::string texture_FilePath, std::string model_FilePath)
	{
		localModel = std::make_shared<Model>(model_FilePath);
		localTexture = std::make_shared<Texture>(texture_FilePath);
	}

	void ObjectHandler::RenderObject(glm::mat4 projection, glm::mat4 view)
	{
		currentShader.use();

		currentShader.setMat4("projection", projection);
		currentShader.setMat4("view", view);

		unsigned int modelID = localModel->getModelID();
		int textureID = localTexture->getTextureID();
		
		glm::mat4 model = glm::mat4(1.0f);
		// Move the model to the position of the coordinates given further up
		//model = glm::translate(model, cubePositions[i]);
		// Rotate each successive model by 20f times the number of loops
		//float angle = 20.0f * i;
		//model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
		// Send the tweaked model values to the shader
		currentShader.setMat4("model", model);

		//glBindVertexArray(modelID);
		currentShader.Render(modelID, textureID);

		glUseProgram(0);

	}
 }