#include "Enemy.h"

namespace Game
{

	Enemy::Enemy(int* health) {}
	Enemy::~Enemy() {}
		
	//Will need to know current score
	void Enemy::EnemyPickMove(std::pair <int, int> currentShells, int playerHealth)
	{
		// Utilize number of shells left (live and dead), player health, and enemy health to decide what to do.
		// Need to figure out where I am going to store all that information
	}
}