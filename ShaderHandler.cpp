#include "ShaderHandler.h"

#include <SDL/SDL.h>

#include <memory>
#include <vector>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

namespace EngineCore
{

	ShaderHandler::ShaderHandler() 
	{
		//create program ID
		//Call shaders to be compiled
		// Link attributes (position of vertexes, texture coordines)
		// Link uniform(already in gpu mem) projection matrix from camera
		// Link varying Texture coord (pass to fragment shader)

		//Shader ourShader("6.2.coordinate_systems.vs", "6.2.coordinate_systems.fs");

		// std::vector<std::shared_ptr<Shader> > shaderList;

		newShader = std::make_shared<Shader>("VertexShader.glsl", "FragmentShader.glsl");
		//Get program id from shader

	}

	ShaderHandler::~ShaderHandler() {};

	void ShaderHandler::Render(std::weak_ptr<Model> newModel, std::weak_ptr<Texture> newTexture, glm::mat4 projMatrix, glm::mat4 transMatrix, glm::mat4 viewMatrix)
	{
		newShader->Bind(projMatrix, transMatrix, viewMatrix);
		//      ---  newShader->Use();
		unsigned int programID = newShader->GetProgramID();
		glUseProgram(programID);

		glBindVertexArray(newModel.lock()->getModelID());
		glBindTexture(GL_TEXTURE_2D, newTexture.lock()->getTextureID());

		//glDisable(GL_STENCIL_TEST);
		
		//glEnable(GL_CULL_FACE);
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glDrawArrays(GL_TRIANGLES, 0, newModel.lock()->GetVertices());

		glDisable(GL_BLEND);
		glDisable(GL_DEPTH_TEST);
		//glDisable(GL_CULL_FACE);

		//Unbind Texture, VAO, Shader Program
		glBindTexture(GL_TEXTURE_2D, 0);
		glBindVertexArray(0);
		//      ---  newShader->Detatch();
		glUseProgram(0);

	}
}