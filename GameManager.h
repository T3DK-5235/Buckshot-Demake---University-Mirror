#pragma once
namespace Game
{
	class GameManager
	{
		// private:
	public:
		// C++ version of abtract classes.
		GameManager();
		~GameManager();

		// Use player health to adjust choice so AI doesn't always go for the kill
		// Allows players a potential come back
		void InitializeGameLoop();
	};
}
