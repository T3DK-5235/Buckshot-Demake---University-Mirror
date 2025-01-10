#include "GameManager.h"
#include "SDL/SDL_Mixer.h"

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

	GameManager::GameManager(std::array<std::weak_ptr<EngineCore::ObjectHandler>, 21> gameObjectArray)
	{
		// Store the passed in list of gameobjects constructed in main 
		gameObjects = gameObjectArray;

		// Initialise some basic values
		baseIncorrectChance = 1;
		playerHealth = 3;
		enemyHealth = 3;

		// Initializes the audio library here as it is only needed in the GameManager class
		Mix_Init(MIX_INIT_MP3);
		if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 1, 1024) < 0) { std::cout << "SDL_mixer could not initialize: " << Mix_GetError() << std::endl; }

		// Sets a base volume for the sound effects
		Mix_VolumeMusic(1);

		// Start the game
		InitRound();
	}

	GameManager::~GameManager() {}

	void GameManager::InitRound()
	{

		// Enums are used to track the progress of the game, allowing player events at certain points and not at others
		currentGameState = ROUND_INIT;
		std::cout << "Game Init Round." << std::endl;
		

		// Move the shotguns out of the way so the player can see the shells
		gameObjects[14].lock()->MoveObject(glm::vec3(0.0f, -2.70f, 1.0f));
		gameObjects[13].lock()->MoveObject(glm::vec3(0.0f, -2.70f, -2.0f));

		// Get total number of shells in this round
		totalShells = GenerateRandomNumber(2, 5);
		// Get the number of the total shells that are live
		// Going from a minimum of 1 shell, to a max of the total number -1 prevents there being a round of just 1 type shell
		liveShells = GenerateRandomNumber(1, totalShells - 1);

		for (int i = 0; i < totalShells; i++)
		{
			// If the shell can be live
			if (i < liveShells)
			{
				// The first 5 objects in the array are live shells 
				// Translate deals in absolute positioning, not relative
				// The x value, corresponding to rightwards from the camera, has to be tweaked every loop for the shell offset position
				gameObjects[i].lock()->MoveObject(glm::vec3((-0.67f + (i * 0.37)), -1.10f, -2.3f));
			}
			else 
			{
				// 5 is added to i, as the first 5 objects are live shells. 
				// If this else statement is run, it means there are no more live shells needed.
				gameObjects[i + 5].lock()->MoveObject(glm::vec3((-0.67f + (i * 0.37)), -1.10f, -2.3f));
			}
		}

		std::cout << "Total Shells: " << totalShells << " and Live Shells: " << liveShells << std::endl;

		currentGameState = ROUND_START;
	}

	void GameManager::StartRound()
	{
		std::cout << "Start New Round" << std::endl;
		// On player clicking enter, move all shells back down to signify round start
		for (int i = 0; i < totalShells; i++)
		{
			if (i < liveShells) { gameObjects[i].lock()->MoveObject(glm::vec3((-0.57f + (i * 0.37)), -2.10f, -2.3f)); }
			else
			{
				gameObjects[i + 5].lock()->MoveObject(glm::vec3((-0.57f + (i * 0.37)), -2.10f, -2.3f));
			}
		}

		currentGameState = ROUND_PLAYER_TURN;

		// Move the shotguns into place to signify the start of the round
		gameObjects[14].lock()->MoveObject(glm::vec3(0.0f, -0.70f, 1.0f));
		gameObjects[13].lock()->MoveObject(glm::vec3(0.0f, -0.70f, -2.0f));
	}

	void GameManager::HandlePlayerTurn(char playerChoice)
	{

		bool currentShellLive = false;
		// This will return a number within the range of the total shell count for this round
		int currentShellDecision = GenerateRandomNumber(1, totalShells);
		// If the picked number is less that or equal to the number of live shells, it is a live shell in the chamber. If not, it is a blank
		if (currentShellDecision <= liveShells) { currentShellLive = true; }

		std::cout << "chosen round shell is live: " << currentShellLive << std::endl;

		// Loads the required sound effects into variables
		Mix_Music* rack_sound = Mix_LoadMUS(rack_filepath);
		Mix_Music* fireLive_sound = Mix_LoadMUS(fireLive_filepath);
		Mix_Music* fireBlank_sound = Mix_LoadMUS(fireBlank_filepath);

		switch(playerChoice)
		{
		case 's':
			std::cout << "rack" << std::endl;
			// Adjust the volume based on the chosen sound
			Mix_VolumeMusic(1);
			Mix_PlayMusic(rack_sound, 1);

			// Pauses the program to let the sound play
			SDL_Delay(1000);

			// Racking just removes the current shell from the chamber
			if (currentShellLive == true) { liveShells--; }
			totalShells--;

			currentGameState = ROUND_ENEMY_TURN;
			break;
		case 'l':
			std::cout << "shoot enemy" << std::endl;

			// If the enemy is shot with a live shell, decrement their health and the number of live shells left, if not, do nothing
			if (currentShellLive == true) 
			{ 
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireLive_sound, 1);
				liveShells--;
				enemyHealth--; 
			} 
			else 
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireBlank_sound, 1);
			}
			SDL_Delay(1000);

			totalShells--;

			currentGameState = ROUND_ENEMY_TURN;
			break;
		case 'r':
			std::cout << "shoot self" << std::endl;

			if (currentShellLive == true)
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireLive_sound, 1);
				liveShells--;
				playerHealth--;
				currentGameState = ROUND_ENEMY_TURN;
			}
			else 
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireBlank_sound, 1);
				// If the player shoots themselves with a blank, they get another turn
				currentGameState = ROUND_PLAYER_TURN;
			}
			SDL_Delay(1000);

			totalShells--;
			break;
		}

		// Free the music to prevent memory leaks
		Mix_FreeMusic(rack_sound);
		Mix_FreeMusic(fireLive_sound);
		Mix_FreeMusic(fireBlank_sound);

		TurnEnd(currentGameState);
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

		Mix_Music* rack_sound = Mix_LoadMUS(rack_filepath);
		Mix_Music* fireLive_sound = Mix_LoadMUS(fireLive_filepath);
		Mix_Music* fireBlank_sound = Mix_LoadMUS(fireBlank_filepath);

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
		else if (randomGuessCalc <= chanceOfLive)
		{
			//Goes here if the choice is based on the percentage calc, and the percentage chosen is over the chance of it being live
			enemyChoice = 'l';
		}
		else if (randomGuessCalc >= 20) { enemyChoice = 'r'; }
		else { enemyChoice = 's'; }
		
		std::cout << "random Guess calc value: " << randomGuessCalc << "  enemy choice: " << enemyChoice << std::endl;

		switch (enemyChoice)
		{
		case 's':
			std::cout << "Enemy rack" << std::endl;
			if (currentShellLive == true) { liveShells--; }
			totalShells--;

			Mix_VolumeMusic(1);
			Mix_PlayMusic(rack_sound, 1);
			SDL_Delay(1000);

			currentGameState = ROUND_PLAYER_TURN;
			break;
		case 'l':
			std::cout << "Enemy shoot player" << std::endl;
			if (currentShellLive == true) 
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireLive_sound, 1);
				liveShells--;
				playerHealth--; 
			}
			else
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireBlank_sound, 1);
			}
			SDL_Delay(1000);

			totalShells--;

			currentGameState = ROUND_PLAYER_TURN;
			break;
		case 'r':
			std::cout << "Enemy shoot self" << std::endl;

			if (currentShellLive == true)
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireLive_sound, 1);
				liveShells--;
				enemyHealth--;
				currentGameState = ROUND_PLAYER_TURN;
			}
			else
			{
				Mix_VolumeMusic(1);
				Mix_PlayMusic(fireBlank_sound, 1);
				currentGameState = ROUND_ENEMY_TURN;
			}
			SDL_Delay(1000);

			totalShells--;
			break;
		}

		Mix_FreeMusic(rack_sound);
		Mix_FreeMusic(fireLive_sound);
		Mix_FreeMusic(fireBlank_sound);

		TurnEnd(currentGameState);
	}

	void GameManager::TurnEnd(GameState currentGameState)
	{
		std::cout << "player health: " << playerHealth << "  enemy health: " << enemyHealth << "\n" << std::endl;

		//Moves the health pips on the board around to show health to the player
		switch (playerHealth)
		{
		case 2:
			gameObjects[15].lock()->MoveObject(glm::vec3(-0.98f, -2.16f, -2.3f));
			break;
		case 1:
			gameObjects[16].lock()->MoveObject(glm::vec3(-0.98f, -2.16f, -2.49f));
			break;
		case 0:
			gameObjects[17].lock()->MoveObject(glm::vec3(-0.98f, -2.16f, -2.68f));
			break;
		}
		switch (enemyHealth)
		{
		case 2:
			gameObjects[18].lock()->MoveObject(glm::vec3(1.08f, -2.16f, -2.3f));
			break;
		case 1:
			gameObjects[19].lock()->MoveObject(glm::vec3(1.08f, -2.16f, -2.49f));
			break;
		case 0:
			gameObjects[20].lock()->MoveObject(glm::vec3(1.08f, -2.16f, -2.68f));
			break;
		}

		// If the enemy or Player run out of health
		if (playerHealth == 0 || enemyHealth == 0)
		{
			bool playerWin;
			if (playerHealth == 0) { playerWin = false; }
			else { playerWin = true; }

			currentGameState = ROUND_END;
			GameEnd(playerWin);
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

		// Only have to call enemy turn, as if it's the player turn, the engine will automatically call the relevant function
		if (currentGameState == ROUND_ENEMY_TURN)
		{
			HandleEnemyTurn();
		}
	}

	void GameManager::GameEnd(bool playerWin)
	{
		std::cout << "GAME OVER" << std::endl;

		Mix_Music* win_sound = Mix_LoadMUS(win_filepath);
		Mix_Music* lose_sound = Mix_LoadMUS(loss_filepath);

		if (playerWin) 
		{ 
			std::cout << "Player Win" << std::endl;
			Mix_VolumeMusic(2);
			Mix_PlayMusic(win_sound, 2);
		}
		else 
		{ 
			std::cout << "Player Lose" << std::endl; 
			Mix_VolumeMusic(2);
			Mix_PlayMusic(lose_sound, 1);
		}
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

	int GameManager::getGameState()
	{
		return currentGameState;
	}
}