#pragma once

namespace EngineCore 
{
	class WindowHandler 
	{

	public:
		WindowHandler();
		~WindowHandler();

		bool InitWindow();

		//int, int
		void ResizeWindow();

		// Set up screen dimension constants
		const int SCREEN_WIDTH = 700;
		const int SCREEN_HEIGHT = 700;

		// The window to render to
		SDL_Window* window;

		// The surface contained by the window
		SDL_Surface* screenSurface;

		SDL_Surface* Image;

		SDL_Rect rect;

		SDL_GLContext Context;
	};
}


