#pragma once
#include <utility>

namespace Game
{
	class Enemy
	{
	// private:
	public:
		// C++ version of abtract classes.
		Enemy(int* health);
		~Enemy();
		
		// Use player health to adjust choice so AI doesn't always go for the kill
		// Allows players a potential come back
		void EnemyPickMove(std::pair <int, int> currentShells, int playerHealth);
	};
}
