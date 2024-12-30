#pragma once

#include <SDL/SDL.h>
#include <iostream>

#include <GL/glew.h>

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

namespace EngineCore
{
	class Shader
    {

	public:
		unsigned int programID;

        std::string vertexCode;
        std::string fragmentCode;

        std::ifstream vShaderFile;
        std::ifstream fShaderFile;

        unsigned int vertex;
        unsigned int fragment;

        std::stringstream vShaderStream;
        std::stringstream fShaderStream;

        const char* vShaderCode;
        const char* fShaderCode;


		Shader(const char*, const char*);

		~Shader();

		//bool InitShader(const char*, const char*);

        void Bind(glm::mat4, glm::mat4, glm::mat4) const;

        void Use();

        void Detatch();

        unsigned int GetProgramID();

        void setBool(const std::string& name, bool value) const;

        void setInt(const std::string& name, int value) const;

        void setFloat(const std::string& name, float value) const;

        void setVec2(const std::string& name, const glm::vec2& value) const;

        void setVec2(const std::string& name, float x, float y) const;

        void setVec3(const std::string& name, const glm::vec3& value) const;

        void setVec3(const std::string& name, float x, float y, float z) const;

        void setVec4(const std::string& name, const glm::vec4& value) const;

        void setVec4(const std::string& name, float x, float y, float z, float w) const;

        void setMat2(const std::string& name, const glm::mat2& mat) const;

        void setMat3(const std::string& name, const glm::mat3& mat) const;

        void setMat4(const std::string& name, const glm::mat4& mat) const;



    private:
        //Error checking function
        void checkCompileErrors(GLuint shader, std::string type);

	};
}
