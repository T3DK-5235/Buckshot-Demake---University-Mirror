#pragma once

#include <OBJ/objgl.h>

namespace EngineCore
{
	class Model
	{
		size_t vertices;
		GLuint modelID;

	public:
		Model(std::string filePath);

		GLuint getModelID() const { return modelID; }

		size_t GetVertices() { return vertices; }
	};
}
