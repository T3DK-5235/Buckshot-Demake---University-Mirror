

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
//#ifdef _DEBUG
//#ifndef DBG_NEW
//#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
//#define new DBG_NEW
//#endif
//#endif  // _DEBUG

#include <SDL/SDL.h>
#include <GL/glew.h>

#include <vector>
#include <memory>
#include <array>
#include <windows.h>

#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Camera.h"
#include "ObjectHandler.h"
#include "GameManager.h"

void processInput(SDL_Window* window);

const unsigned int SCR_WIDTH = 900;
const unsigned int SCR_HEIGHT = 700;

EngineCore::Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;	// Time between current frame and last frame
float lastFrame = 0.0f;

int main(int argc, char* args[])
{
  

	// Initialise SDL
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		std::cout << "SDL could not initialise. SDL_Error: " << SDL_GetError();
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	SDL_Window* window = SDL_CreateWindow("SDL2 Workshop", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCR_WIDTH, SCR_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL); //THIS LINE CAUSES A LEAK
    SDL_Surface* screenSurface;
    SDL_GLContext context;

    screenSurface = SDL_GetWindowSurface(window);
    SDL_UpdateWindowSurface(window);
    context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, context);

    

    glewInit();
    glViewport(0, 0, 900, 700);

    glEnable(GL_DEPTH_TEST);

    std::shared_ptr<EngineCore::ObjectHandler> BlankShell1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> BlankShell2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> BlankShell3 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> BlankShell4 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> BlankShell5 = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> LiveShell1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> LiveShell2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> LiveShell3 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> LiveShell4 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> LiveShell5 = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> enemyMask = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> Shotgun1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> Shotgun2 = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> table = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> shellStorage = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> lifepip_Player1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> lifepip_Player2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> lifepip_Player3 = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> lifepip_Enemy1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> lifepip_Enemy2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> lifepip_Enemy3 = std::make_shared<EngineCore::ObjectHandler>();

    //Array used as this will not change size during runtime
    std::array<std::weak_ptr<EngineCore::ObjectHandler>, 21> gameObjects = { LiveShell1, LiveShell2, LiveShell3, LiveShell4, LiveShell5,
                                                                             BlankShell1, BlankShell2, BlankShell3, BlankShell4, BlankShell5,
                                                                             table, shellStorage, enemyMask, Shotgun1, Shotgun2, 
                                                                             lifepip_Player1, lifepip_Player2, lifepip_Player3,
                                                                             lifepip_Enemy1, lifepip_Enemy2, lifepip_Enemy3 };

    std::shared_ptr<EngineCore::ObjectHandler> compassObj1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> compassObj2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> compassObj3 = std::make_shared<EngineCore::ObjectHandler>();

    std::shared_ptr<EngineCore::ObjectHandler> light = std::make_shared<EngineCore::ObjectHandler>();

    // Create object with a texture string file path, an object string file path, starting position and starting rotation
    // Camera is facing -z, with +x on the right                                                                        //Right, Up, Forward
    BlankShell1->CreateObject("External Files/textures/BoxUV_Blank.png", "External Files/models/Shell2.obj", glm::vec3(-0.57f, -2.10f, -2.3f));
    BlankShell2->CreateObject("External Files/textures/BoxUV_Blank.png", "External Files/models/Shell2.obj", glm::vec3(-0.2f, -2.10f, -2.3f));
    BlankShell3->CreateObject("External Files/textures/BoxUV_Blank.png", "External Files/models/Shell2.obj", glm::vec3(0.17f, -2.10f, -2.3f));
    BlankShell4->CreateObject("External Files/textures/BoxUV_Blank.png", "External Files/models/Shell2.obj", glm::vec3(0.54f, -2.10f, -2.3f));
    BlankShell5->CreateObject("External Files/textures/BoxUV_Blank.png", "External Files/models/Shell2.obj", glm::vec3(0.91f, -2.10f, -2.3f));

    LiveShell1->CreateObject("External Files/textures/BoxUV_Live.png", "External Files/models/Shell2.obj", glm::vec3(-0.57f, -2.10f, -2.3f));
    LiveShell2->CreateObject("External Files/textures/BoxUV_Live.png", "External Files/models/Shell2.obj", glm::vec3(-0.2f, -2.10f, -2.3f));
    LiveShell3->CreateObject("External Files/textures/BoxUV_Live.png", "External Files/models/Shell2.obj", glm::vec3(0.17f, -2.10f, -2.3f));
    LiveShell4->CreateObject("External Files/textures/BoxUV_Live.png", "External Files/models/Shell2.obj", glm::vec3(0.54f, -2.10f, -2.3f));
    LiveShell5->CreateObject("External Files/textures/BoxUV_Live.png", "External Files/models/Shell2.obj", glm::vec3(0.91f, -2.10f, -2.3f));

    enemyMask->CreateObject("External Files/textures/BoxUV_ScaryFace.png", "External Files/models/Mask.obj", glm::vec3(-0.41f, -0.30f, -2.0f));

    Shotgun1->CreateObject("External Files/textures/BoxUV_Shotgun2.png", "External Files/models/Shotgun2.obj", glm::vec3(0.0f, -2.70f, -2.0f));
    Shotgun2->CreateObject("External Files/textures/BoxUV_Shotgun2.png", "External Files/models/Shotgun.obj", glm::vec3(0.0f, -2.70f, 1.0f));

    table->CreateObject("External Files/textures/BoxUV_Table.png", "External Files/models/BuckshotDemake_Table2.obj", glm::vec3(-1.39f, -3.0f, -4.0f));
    shellStorage->CreateObject("External Files/textures/BoxUV_ShellStorage2.png", "External Files/models/ShellStorage.obj", glm::vec3(-1.11f, -1.15f, -2.8f));
    
    lifepip_Player1->CreateObject("External Files/textures/BoxUV_Lifepip.png", "External Files/models/LifePip.obj", glm::vec3(-0.98f, -1.16f, -2.3f));
    lifepip_Player2->CreateObject("External Files/textures/BoxUV_Lifepip.png", "External Files/models/LifePip.obj", glm::vec3(-0.98f, -1.16f, -2.49f));
    lifepip_Player3->CreateObject("External Files/textures/BoxUV_Lifepip.png", "External Files/models/LifePip.obj", glm::vec3(-0.98f, -1.16f, -2.68f));

    lifepip_Enemy1->CreateObject("External Files/textures/BoxUV_LifepipEnemy.png", "External Files/models/LifePip.obj", glm::vec3(1.08f, -1.16f, -2.3f));
    lifepip_Enemy2->CreateObject("External Files/textures/BoxUV_LifepipEnemy.png", "External Files/models/LifePip.obj", glm::vec3(1.08f, -1.16f, -2.49f));
    lifepip_Enemy3->CreateObject("External Files/textures/BoxUV_LifepipEnemy.png", "External Files/models/LifePip.obj", glm::vec3(1.08f, -1.16f, -2.68f));

    // Used to orient myself whilst testing 
    compassObj1->CreateObject("External Files/textures/DirectionTest_Centre.png", "External Files/models/CompassBlock.obj", glm::vec3(0.0f, 0.0f, 4.0f));
    compassObj2->CreateObject("External Files/textures/DirectionTest_North.png", "External Files/models/CompassBlock.obj", glm::vec3(1.0f, 0.0f, 4.0f));
    compassObj3->CreateObject("External Files/textures/DirectionTest_East.png", "External Files/models/CompassBlock.obj", glm::vec3(0.0f, 0.0f, 3.0f));

    light->CreateObject("External Files/textures/DirectionTest_Centre.png", "External Files/models/CompassBlock.obj", glm::vec3(0.0f, 1.5f, -1.0f));

    // Creates the gamemanager class then passes the weak pointers to it, this way it can change positions of objects for this (EngineCore) class to respond to
    std::shared_ptr<GameCore::GameManager> gameManager = std::make_shared<GameCore::GameManager>(gameObjects);

    bool quit = false;
    float currentFrame = SDL_GetPerformanceCounter();

    

    while (quit == false)
    {
        SDL_SetRelativeMouseMode(SDL_TRUE);

        lastFrame = currentFrame;
        currentFrame = SDL_GetPerformanceCounter();
        deltaTime = (float)(((currentFrame - lastFrame) * 10) / SDL_GetPerformanceFrequency());

        const Uint8* keystate = SDL_GetKeyboardState(NULL);
        //const Uint32 mousestate = SDL_GetMouseState(NULL, NULL);

        // Checks for keyboard input returning an input agnostic enum
        if (keystate[SDL_SCANCODE_W]) { camera.ProcessKeyboard(FORWARD, deltaTime); }
        if (keystate[SDL_SCANCODE_S]) { camera.ProcessKeyboard(BACKWARD, deltaTime); }
        if (keystate[SDL_SCANCODE_A]) { camera.ProcessKeyboard(LEFT, deltaTime); }
        if (keystate[SDL_SCANCODE_D]) { camera.ProcessKeyboard(RIGHT, deltaTime); }

        if (keystate[SDL_SCANCODE_RETURN]) 
        { 
            // ROUND_START
            if (gameManager->getGameState() == 1)
            {
                gameManager->StartRound();
            }
        }

        if (keystate[SDL_SCANCODE_SPACE]) {

            // ROUND_PLAYER_TURN
            if (gameManager->getGameState() == 2)
            {
                gameManager->HandlePlayerTurn('s');
            }
        }

        // If escape is pressed, exit the while loop and end the program
        if (keystate[SDL_SCANCODE_ESCAPE]) { break; }

        SDL_Event e;

        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
            {
                quit = true;
            }

            if (e.type == SDL_MOUSEMOTION)
            {
                // Allows smooth camera motion when moving the mouse around the scene

                float xpos = static_cast<float>(e.motion.xrel);
                float ypos = static_cast<float>(e.motion.yrel);
                if (firstMouse)
                {
                    lastX = xpos;
                    lastY = ypos;
                    firstMouse = false;
                }

                float xoffset = xpos - lastX;
                // Y offset is reversed as y-coordinates start at the bottom
                float yoffset = lastY - ypos;

                lastX = xpos;
                lastY = ypos;

                //std::cout << "xpos: " << xpos << "    and ypos:  " << ypos << std::endl;
                camera.ProcessMouseMovement(xpos, ypos, deltaTime);
            }

            if (e.type == SDL_MOUSEBUTTONDOWN)
            {
                // Mouse clicks are all under e.button, so have to button.button to get the specific mouse button clicked.
                if (e.button.button == SDL_BUTTON_LEFT)
                {

                    std::cout << "left mouse click and the current state is: " << gameManager->getGameState() << std::endl;

                    // ROUND_PLAYER_TURN
                    if (gameManager->getGameState() == 2)
                    {
                        gameManager->HandlePlayerTurn('l');
                    }
                }
                if (e.button.button == SDL_BUTTON_RIGHT)
                {

                    // ROUND_PLAYER_TURN
                    if (gameManager->getGameState() == 2)
                    {
                        gameManager->HandlePlayerTurn('r');
                    }
                }
            }
        }

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        

        // Primarily handles camera FOV and scene depth
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

        // Handles the camera location along with it's movement/position around the scene
        glm::mat4 view = camera.GetViewMatrix();

        // Lock is used to prevent the value of the weak pointer from changing whilst in use. 

        for (int i = 0; i < gameObjects.size(); i++)
        {
            gameObjects[i].lock()->UpdateCameraPosition(camera.Position);
            gameObjects[i].lock()->RenderObject(projection, view, false);
        }

        table->RenderObject(projection, view, false);

        shellStorage->RenderObject(projection, view, false);

        enemyMask->RotateObject(180.0f, 'y');
        enemyMask->RenderObject(projection, view, false);

        // Blocks used for spatial direction whilst in the game testing
        compassObj1->RenderObject(projection, view, false);
        compassObj2->RenderObject(projection, view, false);
        compassObj3->RenderObject(projection, view, false);

        light->RenderObject(projection, view, true);

        // Swap the preexisting buffer to the one just drawn
        SDL_GL_SwapWindow(window);

    }

    SDL_Quit();

    //free(window);
    //free(screenSurface);

    SDL_GL_DeleteContext(screenSurface);
    SDL_DestroyWindow(window);

    //_CrtMemDumpAllObjectsSince(NULL);

    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
    _CrtDumpMemoryLeaks();

    return 0;
}