#pragma once
#include <SDL/SDL.h>
#include <iostream>

#include <GL/glew.h>

#include "WindowHandler.h"


namespace EngineCore
{


	WindowHandler::WindowHandler()
	{
		// Create window
	}

	WindowHandler::~WindowHandler() 
	{
		SDL_GL_DeleteContext(Context);
		SDL_DestroyWindow(window);
	}
	
	bool WindowHandler::InitWindow()
	{

		std::cout << SCREEN_WIDTH;
		window = SDL_CreateWindow("SDL2 Workshop", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);

		if (window == NULL)
		{
			std::cout << "Window could not be created. SDL_Error: " << SDL_GetError();
		}

		// Get the window surface
		screenSurface = SDL_GetWindowSurface(window);
		// Fill the surface a colour of your choice (r, g, b)
		//SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0xFF, 0x00, 0x00)); // 0x ensures it is base 16
		//glcolor
		// Update the surface
		SDL_UpdateWindowSurface(window);

		//Create the OpenGL context
		Context = SDL_GL_CreateContext(window);

		glewInit();

		glViewport(0, 0, 700, 700);

		/*Image = SDL_LoadBMP("images/Image.bmp");

		if (Image == NULL) {
			printf("Went wrong :(");
		}

		rect.x = SCREEN_WIDTH / 4;
		rect.y = SCREEN_HEIGHT / 4;
		rect.w = SCREEN_WIDTH / 2;
		rect.h = SCREEN_HEIGHT / 2;*/

		return true;
	}

	// int newWidth, int newHeight
	// Unsure if to pass in new values from core, or to grab them from in here?
	void WindowHandler::ResizeWindow()
	{
		// Currently just setting them to the same values, will need to change this.
		glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	}

}