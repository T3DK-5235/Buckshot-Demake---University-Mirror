#include <SDL/SDL.h>
#include <iostream>

#include <GL/glew.h>

#include <vector>
#include <memory>

#include <windows.h>

#include "WindowHandler.h"
#include "EventHandler.h"

#include "ModelHandler.h"
#include "TextureHandler.h"
#include "ShaderHandler.h"
#include "Camera.h"



//using namespace EngineCore;

//double PCFreq = 0.0;
//__int64 CounterStart = 0;
//
//int main(int argc, char* args[])
//{
//
//	// Initialise SDL
//	if (SDL_Init(SDL_INIT_VIDEO) < 0)
//	{
//		std::cout << "SDL could not initialise. SDL_Error: " << SDL_GetError();
//	}
//
//
//	// Use OpenGL 4.3 core profile
//	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
//	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
//	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
//
//	// Turn on double buffering with a 24bit Z buffer
//	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
//	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
//
//	// Currently in Shader Handler
//	/*glCullFace(GL_BACK);
//	glEnable(GL_CULL_FACE);
//	glEnable(GL_DEPTH_TEST);*/
//
//	//EngineCore::Camera camera = EngineCore::Camera();
//	EngineCore::WindowHandler windowHandler = EngineCore::WindowHandler();
//	windowHandler.InitWindow();
//
//	// The game loop
//	bool quit = false;
//	SDL_Event e;
//
//	double t = 0.0;
//	double dt = 1 / 60.0;
//
//	/*LARGE_INTEGER liPerformanceCount;
//	double currentTime = QueryPerformanceCounter(&liPerformanceCount);*/
//
//	// Vector that stores all events in the program. Other classes can subscribe to these events
//	std::vector<std::shared_ptr<EventSystem::Event> > Events;
//
//	std::shared_ptr<EventSystem::Event> newEvent = std::make_shared<EventSystem::Event>();
//	Events.emplace_back(newEvent);
//	std::shared_ptr<EventSystem::EventListener> newEventListener = std::make_shared<EventSystem::EventListener>(*newEvent);
//
//	std::shared_ptr<EngineCore::ModelHandler> modelHandler = std::make_shared<EngineCore::ModelHandler>();
//	std::shared_ptr<EngineCore::TextureHandler> textureHandler = std::make_shared<EngineCore::TextureHandler>();
//	std::shared_ptr<EngineCore::ShaderHandler> shaderHandler = std::make_shared<EngineCore::ShaderHandler>();
//	std::shared_ptr<EngineCore::Camera> camera = std::make_shared<EngineCore::Camera>();
//	//glm::vec3(0.0f, 0.0f, 3.0f)
//
//	std::string filePath;
//	//LowLevel_Workshop_1 BoxTest
//	filePath = "External Files/models/Curuthers.obj";
//	modelHandler->CreateModel(filePath);
//
//	const char* filePath2;
//	//TestSquare Blank
//	filePath2 = "External Files/textures/Whiskers_diffuse.png";
//	textureHandler->CreateTexture(filePath2);
//
//	int totalModelNum;
//
//	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
//	glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
//	glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
//
//	int currentFrame = SDL_GetPerformanceCounter();
//	int previousFrame = 0;
//	float deltaTime = 0;
//
//	while (quit == false)
//	{
//		previousFrame = currentFrame;
//		currentFrame = SDL_GetPerformanceCounter();
//		deltaTime = (float)(((currentFrame - previousFrame) * 1000) / SDL_GetPerformanceFrequency());
//
//		glm::mat4 prodMatrix = camera->CreateProdMatrix();
//		glm::mat4 viewMatrix = camera->GetViewMatrix();
//		//std::cout << currentTime;
//		//glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
//
//		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
//
//		//glm::mat4 viewMatrix = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
//
//		glm::mat4 transMatrix = glm::mat4(1.0f);
//		transMatrix = glm::translate(transMatrix, glm::vec3(0.0f, 0.0f, -3.0f));
//		transMatrix = glm::rotate(transMatrix, glm::radians(160.0f), glm::vec3(0.0, 1.0, 0.0));
//		transMatrix = glm::rotate(transMatrix, glm::radians(10.0f), glm::vec3(1.0, 0.0, 0.0));
//		//Dividing SDL_GetTicks by 100 as it was much too fast for reasonable movement
//		//transMatrix = glm::rotate(transMatrix, ((float)SDL_GetTicks() / 1000), glm::vec3(1.0f, 1.0f, 1.0f));
//
//		totalModelNum = modelHandler->getTotalModelCount();
//		for (int i = 0; i < totalModelNum; i++)
//		{
//			shaderHandler->Render(modelHandler->GetModel(i), textureHandler->GetTexture(i), prodMatrix, transMatrix, viewMatrix);
//		}
//
//		// Check for input
//		while (SDL_PollEvent(&e))
//		{
//			if (e.type == SDL_QUIT)
//			{
//				quit = true;
//			}
//
//			else if (e.type == SDL_KEYDOWN)
//			{
//				//Select surfaces based on key press
//				switch (e.key.keysym.sym)
//				{
//				case SDLK_UP:
//					//windowHandler.UpdateBackground(0xAA, 0xFF, 0x00);
//					break;
//
//				case SDLK_DOWN:
//					newEvent->Raise("Test Press Down");
//
//					break;
//
//				case SDLK_LEFT:
//					newEvent->Raise("Test Press Left");;
//					break;
//
//					/*case SDLK_RIGHT:
//						;
//						break;*/
//				}
//
//
//			}
//
//			else if (e.type == SDL_WINDOWEVENT)
//			{
//				// There are multiple window events, so have to check for specifically size changed.
//				if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
//				{
//					windowHandler.ResizeWindow();
//				}
//			}
//
//			//
//
//		}
//
//		const Uint8* keystate = SDL_GetKeyboardState(NULL);
//
//		if (keystate[SDL_SCANCODE_W]) { camera->ProcessKeyState(deltaTime, camera->FORWARD); }
//		if (keystate[SDL_SCANCODE_S]) { camera->ProcessKeyState(deltaTime, camera->BACKWARD); }
//		if (keystate[SDL_SCANCODE_A]) { camera->ProcessKeyState(deltaTime, camera->LEFT); }
//		if (keystate[SDL_SCANCODE_D]) { camera->ProcessKeyState(deltaTime, camera->RIGHT); }
//		//// Update the Scene
//		//GL_Update(fElapsedTime);
//
//		//// Render the scene
//		//GL_Render();
//
//		//// Swap the back-buffer and present the render
//		SDL_GL_SwapWindow(windowHandler.window);
//	}
//
//	/* Clean Up*/
//
//	// Destroy things before quiting SDL
//
//	windowHandler.~WindowHandler();
//
//	SDL_Quit();
//
//	return 0;
//}





////static inline int64_t GetTicks()
//int64_t GetTicks()
//{
//	LARGE_INTEGER ticks;
//	if (!QueryPerformanceCounter(&ticks))
//	{
//		throw std::runtime_error("Time check failed");
//	}
//	return ticks.QuadPart;
//}

