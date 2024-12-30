#pragma once

#include "Model.h"

namespace EngineCore 
{
	class ModelHandler
	{
		size_t vertices;

		std::vector<std::shared_ptr<Model> > modelList;

	public:
		ModelHandler();
		~ModelHandler();

		void CreateModel(std::string filePath);

		std::weak_ptr<Model> GetModel(int i) { return modelList[i]; }

		int getTotalModelCount() { return modelList.size(); }
	};
}
