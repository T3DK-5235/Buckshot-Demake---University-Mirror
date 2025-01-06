#pragma once
#include <vector>
#include <memory>

//Is needed so I can send pointers over from engine core to allow game object movement
#include "ObjectHandler.h"

namespace GameCore
{
	class GameManager
	{
		std::vector<int> loadedShells;

		const int SHELL_MAX = 2;
		const int SHELL_MIN = 5;

	public:
		GameManager(std::weak_ptr<EngineCore::ObjectHandler> gameObjects[]);

		~GameManager();

		void InitRound();

		void HandlePlayerTurn();

		int GenerateRandomNumber(int rangeMax, int rangeMin);
	};
}
