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

		enum GameState currentGameState;

		const char* rack_filepath = "External Files/sounds/677662__zekybomb__rack-12-guage-shotgun.mp3";
		const char* fireLive_filepath = "External Files/sounds/660299__hyperix6__shotgun-fire.mp3";
		const char* fireBlank_filepath = "External Files/sounds/256116__kwahmah_02__click.mp3";
		const char* win_filepath = "External Files/sounds/535840__evretro__8-bit-mini-win-sound-effect.mp3";
		const char* loss_filepath = "External Files/sounds/350980__cabled_mess__lose_c_08.mp3";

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
