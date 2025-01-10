#include "Shader.h"

namespace EngineCore
{
    Shader::Shader(const char* vertexPath, const char* fragmentPath)
    {

        std::string vertexCode;
        std::string fragmentCode;

        std::ifstream vShaderFile;
        std::ifstream fShaderFile;

        std::stringstream vShaderStream;
        std::stringstream fShaderStream;

        vShaderFile.open(vertexPath);
        // Read the contents of the shader code file into the shader stream
        vShaderStream << vShaderFile.rdbuf();
        vShaderFile.close();

        fShaderFile.open(fragmentPath);
        fShaderStream << fShaderFile.rdbuf();
        fShaderFile.close();

        // Convert code from shaders into strings
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();

        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();

        // Shader compilation
        unsigned int vertex;
        unsigned int fragment;

        // Vertex shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);

        // Fragment Shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);

        // Constructing the shader program
        // Attaching the fragment and vertex shader to the shader
        // Linking the shader to the shader program
        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);

        // Delete the shaders as they're now linked into the program
        glDeleteShader(vertex);
        glDeleteShader(fragment);

    }

    // Run the shader by passing in the ID from above
    void Shader::use() const
    {
        glUseProgram(ID);
    }

    void Shader::Render(unsigned int modelID, int textureID)
    {
        glBindVertexArray(modelID);

        glBindTexture(GL_TEXTURE_2D, textureID);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
}