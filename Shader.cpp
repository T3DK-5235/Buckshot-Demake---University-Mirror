#include "Shader.h"



namespace EngineCore
{

	Shader::Shader(const char* vertexPath, const char* fragmentPath)
	{

        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try
        {
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);

            // Get contents of file 
            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();

            vShaderFile.close();
            fShaderFile.close();

            vertexCode = vShaderStream.str();
            fragmentCode = fShaderStream.str();
        }
        catch (std::ifstream::failure& e)
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
        }

        vShaderCode = vertexCode.c_str();
        fShaderCode = fragmentCode.c_str();

        // vertex shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX");


        //fragment shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");

        programID = glCreateProgram();
       

        // shader Program
        
        glAttachShader(programID, vertex);
        glAttachShader(programID, fragment);


        glBindAttribLocation(programID, 0, "position");
        glBindAttribLocation(programID, 1, "fileTextCoord");
        // normals prep       glBindAttribLocation(programID, 2, "Normals");
        glLinkProgram(programID);
        checkCompileErrors(programID, "PROGRAM");

        // delete shaders as they are now stored elsewhere within the program (On the GPU to be exact)
        glDeleteShader(vertex);
        glDeleteShader(fragment);
	}

	Shader::~Shader(){}

    void Shader::Bind(glm::mat4 projMatrix, glm::mat4 transMatrix, glm::mat4 viewMatrix) const
    {
        glUseProgram(programID);
        glProgramUniformMatrix4fv(programID, glGetUniformLocation(programID, "projection"), 1, GL_FALSE, glm::value_ptr(projMatrix));
        glProgramUniformMatrix4fv(programID, glGetUniformLocation(programID, "model"), 1, GL_FALSE, glm::value_ptr(transMatrix));
        glProgramUniformMatrix4fv(programID, glGetUniformLocation(programID, "view"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
        glUseProgram(0);
    }

    void Shader::Use()
    {
        glUseProgram(programID);
    }

    void Shader::Detatch()
    {
        glUseProgram(0);
    }

    unsigned int Shader::GetProgramID()
    {
        return programID;
    }

    // utility function for checking shader compilation/linking errors.
    // ------------------------------------------------------------------------
    void Shader::checkCompileErrors(GLuint shader, std::string type)
    {
        GLint success;
        GLchar infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
    }
}