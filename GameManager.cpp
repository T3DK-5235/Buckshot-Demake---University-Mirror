#include "GameManager.h"

#include <random>

namespace GameCore
{
	enum GameState {
		ROUND_INIT = 0,
		ROUND_START = 1,
		ROUND_PLAYER_TURN = 2,
		ROUND_ENEMY_TURN = 3,
		ROUND_END = 4
	};

	// A vector (dynamic array) that stores a series of 1s or 0s depending if a chosen shell is live or blank
	// The size of the vector will vary from 2 - 5 depending on the randomly chosen number of shells for that round.
	std::vector<int> loadedShells;

	GameManager::GameManager(std::array<std::weak_ptr<EngineCore::ObjectHandler>, 15> gameObjectArray)
	{
		//set up listeners for various events from core here

		//Pass in game object array so I can move the gameobjects during play

		//GameState currentGameState = INIT;

		gameObjects = gameObjectArray;

		baseIncorrectChance = 1;

		playerHealth = 3;
		enemyHealth = 3;

		InitRound();
		
		
	}

	GameManager::~GameManager() {}

	void GameManager::InitRound()
	{
		currentGameState = ROUND_INIT;
		
		std::cout << "Game Init Round." << std::endl;

		// Get total number of shells in this round
		totalShells = GenerateRandomNumber(2, 5);
		// Get the number of the total shells that are live
		liveShells = GenerateRandomNumber(0, totalShells);

		for (int i = 0; i < totalShells; i++)
		{
			// If the shell can be live
			if (i < liveShells)
			{
				// The first 5 objects in the array are live shells 
				// Translate deals in absolute positioning, not relative
				// The x value, corresponding to rightwards from the camera, has to be tweaked every loop for the shell offset position
				gameObjects[i].lock()->MoveObject(glm::vec3((-0.57f + (i * 0.37)), -1.10f, -2.3f));
			}
			else 
			{
				// 5 is added to i, as the first 5 objects are live shells. 
				// If this else statement is run, it means there are no more live shells needed.
				gameObjects[i + 5].lock()->MoveObject(glm::vec3((-0.57f + (i * 0.37)), -1.10f, -2.3f));
			}
		}

		std::cout << "Total Shells: " << totalShells << " and Live Shells: " << liveShells << std::endl;

		/*HandlePlayerTurn();*/

		currentGameState = ROUND_START;
	}

	void GameManager::StartRound()
	{
		std::cout << "Start New Round" << std::endl;
		// On player clicking enter, move all shells back down to signify round start
		for (int i = 0; i < totalShells; i++)
		{
			if (i < liveShells)
			{
				gameObjects[i].lock()->MoveObject(glm::vec3((-0.57f + (i * 0.37)), -2.10f, -2.3f));
			}
			else
			{
				gameObjects[i + 5].lock()->MoveObject(glm::vec3((-0.57f + (i * 0.37)), -2.10f, -2.3f));
			}
		}

		currentGameState = ROUND_PLAYER_TURN;

		// Move the player shotgun into place to signify visually that it's their turn
		gameObjects[14].lock()->MoveObject(glm::vec3(1.0f, -0.70f, 1.0f));
	}

	void GameManager::HandlePlayerTurn(char playerChoice)
	{
		// Get the player Shotgun and move it into view

		bool currentShellLive = false;
		//This will return a number within the range of the total shell count for this round
		int currentShellDecision = GenerateRandomNumber(1, totalShells);
		// If the picked number is less that or equal to the number of live shells, it is a live shell in the chamber. If not, it is a blank
		if (currentShellDecision <= liveShells) { currentShellLive = true; }

		std::cout << "chosen round shell is live: " << currentShellLive << std::endl;
		
		switch(playerChoice)
		{
		case 's':
			std::cout << "rack" << std::endl;
			// Racking just removes the current shell from the chamber
			if (currentShellLive == true) { liveShells--; }
			totalShells--;

			currentGameState = ROUND_ENEMY_TURN;
			break;
		case 'l':
			std::cout << "shoot enemy" << std::endl;
			// If the enemy is shot with a live shell, decrement their health, if not, do nothing
			if (currentShellLive == true) { enemyHealth--; }
			totalShells--;

			currentGameState = ROUND_ENEMY_TURN;
			break;
		case 'r':
			std::cout << "shoot self" << std::endl;

			if (currentShellLive == true)
			{
				playerHealth--;
				currentGameState = ROUND_ENEMY_TURN;
			}
			else 
			{
				// If the player shoots themselves with a blank, they get another turn
				currentGameState = ROUND_PLAYER_TURN;
			}

			totalShells--;
			break;
		}

		// Removes the player shotgun from view
		gameObjects[14].lock()->MoveObject(glm::vec3(0.0f, -0.70f, 1.0f));

		TurnEnd(currentGameState);

		// If the current game state is still the players turn, don't handle an enemy turn
		/*if (currentGameState != ROUND_PLAYER_TURN) {
			HandleEnemyTurn();
		}*/
		
	}

	void GameManager::HandleEnemyTurn()
	{
		char enemyChoice;
		bool currentShellLive = false;
		//This will return a number within the range of the total shell count for this round
		int currentShellDecision = GenerateRandomNumber(1, totalShells);
		// If the picked number is less that or equal to the number of live shells, it is a live shell in the chamber. If not, it is a blank
		if (currentShellDecision <= liveShells) { currentShellLive = true; }

		std::cout << "chosen round shell is live: " << currentShellLive << std::endl;

		// The enemy first calculates the chance of a live shell
		// Leaving this value as is, would make the enemy pretty accurate, as it knows the shell count and probabilities each turn, which the player may forget
		float chanceOfLive = (liveShells / totalShells) * 100;

		// To account for this accuracy benefit, the computer has between a 1% and 15% chance of foregoing this chance
		// This 10% base can increase if the pc keeps getting it right, and will be reset if it is wrong again
		float chanceToGuessRandom = GenerateRandomNumber(baseIncorrectChance, 15);
		float randomGuessCalc = GenerateRandomNumber(0, 100);
		// If the value for being wrong is greater than or equal to a chosen value, the computer will choose a random answer
		if (chanceToGuessRandom >= randomGuessCalc)
		{
			// Third chance for each random option 
			if (randomGuessCalc >= chanceToGuessRandom / 3) { enemyChoice = 'l'; }
			else if (randomGuessCalc >= (chanceToGuessRandom / 3) * 2) { enemyChoice = 'r'; }
			else { enemyChoice = 's'; }
		}
		else if (randomGuessCalc >= chanceOfLive)
		{
			//Goes here if the choice is based on the percentage calc, and the percentage chosen is over the chance of it being live
			enemyChoice = 'l';
		}
		else if (randomGuessCalc >= 20) { enemyChoice = 'r'; }
		else { enemyChoice = 's'; }
		

		switch (enemyChoice)
		{
		case 's':
			std::cout << "Enemy rack" << std::endl;
			if (currentShellLive == true) { liveShells--; }
			totalShells--;

			currentGameState = ROUND_PLAYER_TURN;
			break;
		case 'l':
			std::cout << "Enemy shoot player" << std::endl;
			if (currentShellLive == true) { playerHealth--; }
			totalShells--;

			currentGameState = ROUND_PLAYER_TURN;
			break;
		case 'r':
			std::cout << "Enemy shoot self" << std::endl;

			if (currentShellLive == true)
			{
				enemyHealth--;
				currentGameState = ROUND_PLAYER_TURN;
			}
			else
			{
				currentGameState = ROUND_ENEMY_TURN;
			}

			totalShells--;
			break;
		}

		TurnEnd(currentGameState);
	}

	void GameManager::TurnEnd(GameState currentGameState)
	{
		std::cout << "player health: " << playerHealth << "  enemy health: " << enemyHealth << "\n" << std::endl;

		// If the enemy or Player run out of health
		if (playerHealth == 0 || enemyHealth == 0)
		{
			currentGameState = ROUND_END;
			GameEnd();
			return;
		}

		// If there are no shells left
		if (totalShells == 0)
		{
			currentGameState = ROUND_END;
			// Start a new round
			std::cout << "No rounds are left" << std::endl;
			InitRound();
			return;
		}

		// Only have to check for enemy turn, as if it's the player turn, the engine will automatically call the relevant function
		if (currentGameState == ROUND_ENEMY_TURN)
		{
			HandleEnemyTurn();
		}
	}

	void GameManager::GameEnd()
	{
		std::cout << "GAME IS OVAH" << std::endl;
	}



	int GameManager::GenerateRandomNumber(int rangeMax, int rangeMin)
	{
		// Gets a pseudo random number from the pc hardware. This will be used for shell generation
		std::random_device initialRandomNumber;
		// Uses the initial number as a seed for the MT19937 random algorithm
		std::mt19937 gen(initialRandomNumber());
		// Set the range for the random number. In this case I want from 2 to 5 shells for each round.
		std::uniform_int_distribution<> distr(rangeMax, rangeMin);

		return distr(gen);
	}

	// Attempted use of enum passed in, but namespace caused issues
	//void GameManager::setCurrentKeypress(int keyValue)
	//{
	//	// Cast int to Keyvalue enum for use in player input checking
	//	recentKeyValue = static_cast<Keyvalue>(keyValue);
	//	std::cout << "input got: " << keyValue << std::endl;
	//}

	int GameManager::getGameState()
	{
		return currentGameState;
	}
}