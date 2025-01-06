#include "GameManager.h"
#include <random>

namespace GameCore
{
	// A vector (dynamic array) that stores a series of 1s or 0s depending if a chosen shell is live or blank
	// The size of the vector will vary from 2 - 5 depending on the randomly chosen number of shells for that round.
	std::vector<int> loadedShells;

	GameManager::GameManager(std::weak_ptr<EngineCore::ObjectHandler> gameObjects[])
	{
		//set up listeners for various events from core here

		//Pass in game object array so I can move the gameobjects during play

		
		
		
	}

	GameManager::~GameManager() {}

	void GameManager::InitRound()
	{
		//get number of shells
		// decide on number of live vs blank

	}


	void GameManager::HandlePlayerTurn()
	{
		//Clear all inputs in eventlistener
		// 
		// Move shotgun onto screen
		// 
		// If input is lmb then shoot enemy
		// If input is rmb then shoot self
		// If input is space then rack shotgun SDL_SCANCODE_SPACE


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
}