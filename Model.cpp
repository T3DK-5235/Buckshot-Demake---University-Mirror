
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>


#include "Model.h"

namespace EngineCore
{
	Model::Model(std::string filePath)
	{
		//vertices is an empty var that will be filled and used
		modelID = objLoadModel(filePath, vertices);

	}


	// Getter is in the header as an inline function declaration
}