#pragma once

#include <vector>
#include <memory>

//Is needed so I can send pointers over from engine core to allow game object movement
#include "ObjectHandler.h"
#include <array>

namespace GameCore
{
	class GameManager
	{
		std::vector<int> loadedShells;

		const int SHELL_MAX = 2;
		const int SHELL_MIN = 5;

		int totalShells;
		int liveShells;

		int playerHealth;
		int enemyHealth;

		int baseIncorrectChance;

		//enum Keyvalue recentKeyValue;

		enum GameState currentGameState;
		// 1 = round start

		std::array<std::weak_ptr<EngineCore::ObjectHandler>, 21> gameObjects;

	public:
		GameManager(std::array<std::weak_ptr<EngineCore::ObjectHandler>, 21> gameObjects);

		~GameManager();

		void InitRound();

		void StartRound();

		void HandlePlayerTurn(char playerChoice);

		int GenerateRandomNumber(int rangeMax, int rangeMin);

		void HandleEnemyTurn();

		void TurnEnd(GameState currentGameState);

		void GameEnd(bool playerWin);

		//void setCurrentKeypress(int);

		int getGameState();
	};
}
