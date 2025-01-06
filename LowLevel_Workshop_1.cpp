// GAM703 SDL Workshop

#include <SDL/SDL.h>
#include <GL/glew.h>

#include <vector>
#include <memory>
#include <windows.h>

#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//#include "Shader.h"
#include "Camera.h"
//#include "ModelHandler.h"
#include "ObjectHandler.h"
#include "GameManager.h"

void processInput(SDL_Window* window);

const unsigned int SCR_WIDTH = 900;
const unsigned int SCR_HEIGHT = 700;

Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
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

	SDL_Window* window = SDL_CreateWindow("SDL2 Workshop", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCR_WIDTH, SCR_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);
    SDL_Surface* screenSurface;
    SDL_GLContext context;

    screenSurface = SDL_GetWindowSurface(window);
    SDL_UpdateWindowSurface(window);
    context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, context);

    glewInit();
    glViewport(0, 0, 900, 700);

    glEnable(GL_DEPTH_TEST);

	//Shader ourShader("vertex.glsl", "fragment.glsl");
    //std::shared_ptr<EngineCore::ModelHandler> modelHandler = std::make_shared<EngineCore::ModelHandler>();

    //Shader currentShader("vertex.glsl", "fragment.glsl");
    std::shared_ptr<EngineCore::ObjectHandler> objectHandler1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> objectHandler2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> objectHandler3 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> objectHandler4 = std::make_shared<EngineCore::ObjectHandler>();

    // I know exactly how many objects are needed in the array, so it isn't worth making a vector.
    std::weak_ptr<EngineCore::ObjectHandler> gameObjects[5] = { objectHandler1 , objectHandler2 , objectHandler3 , objectHandler4 };

    std::shared_ptr<EngineCore::ObjectHandler> compassObj1 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> compassObj2 = std::make_shared<EngineCore::ObjectHandler>();
    std::shared_ptr<EngineCore::ObjectHandler> compassObj3 = std::make_shared<EngineCore::ObjectHandler>();

    glm::vec3 cubePositions[] = {
        glm::vec3(0.0f,  0.0f,  0.0f),
        glm::vec3(2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3(2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3(1.3f, -2.0f, -2.5f),
        glm::vec3(1.5f,  2.0f, -2.5f),
        glm::vec3(1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };

    /*std::string filePath;
    filePath = "External Files/models/Shell.obj";
    modelHandler->CreateModel(filePath);*/

    //unsigned int texture;
    //glGenTextures(1, &texture);    
    //glBindTexture(GL_TEXTURE_2D, texture);
    //// Set the texture wrapping parameters
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR); // Using nearest neighbour filtering as all textures are pixelart based
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    //int width;
    //int height;
    //int nrChannels;
    //
    //unsigned char* data = stbi_load("External Files/textures/BoxUV_Blank.png", &width, &height, &nrChannels, 0);
    //if (data)
    //{
    //    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    //    glGenerateMipmap(GL_TEXTURE_2D);
    //}
    //else
    //{
    //    std::cout << "Failed to load texture" << std::endl;
    //}
    //std::cout << "Width " << width << ", Height " << height << ", and depth " << nrChannels << ", of image" << std::endl;

    //stbi_image_free(data);
    

    
    //ourShader.use();
    // Initial binding of shader sampler and texture var
    //ourShader.setInt("texture", 0);

    // Create object with a texture string file path, an object string file path, starting position and starting rotation
    // Camera is facing -z, with +x on the right                                                                        //Right, Up, Forward
    objectHandler1->CreateObject("External Files/textures/BoxUV_Blank.png", "External Files/models/Shell.obj", glm::vec3(0.82f, -2.10f, -6.3f));
    objectHandler2->CreateObject("External Files/textures/BoxUV_Live.png", "External Files/models/Shell.obj", glm::vec3(0.82f, -1.10f, -6.3f));
    objectHandler3->CreateObject("External Files/textures/BoxUV_Table.png", "External Files/models/BuckshotDemake_Table2.obj", glm::vec3(0.0f, -3.0f, -8.0f));
    objectHandler4->CreateObject("External Files/textures/BoxUV_ShellStorage.png", "External Files/models/BuckshotDemake_ShellStorage.obj", glm::vec3(0.38f, -1.15f, -6.8f));
    
    // Used to orient myself whilst testing 
    compassObj1->CreateObject("External Files/textures/DirectionTest_Centre.png", "External Files/models/CompassBlock.obj", glm::vec3(0.0f, 0.0f, 0.0f));
    compassObj2->CreateObject("External Files/textures/DirectionTest_North.png", "External Files/models/CompassBlock.obj", glm::vec3(1.0f, 0.0f, 0.0f));
    compassObj3->CreateObject("External Files/textures/DirectionTest_East.png", "External Files/models/CompassBlock.obj", glm::vec3(0.0f, 0.0f, -1.0f));
    // ourShader.setInt("texture2", 1); // Only used for multiple textures on one object

    // Creates the gamemanager class then passes the weak pointers to it, this way it can change positions of objects for this (EngineCore) class to respond to
    std::shared_ptr<GameCore::GameManager> GameManager = std::make_shared<GameCore::GameManager>(gameObjects);

    bool quit = false;
    float currentFrame = SDL_GetPerformanceCounter();

    while (quit == false)
    {
        SDL_SetRelativeMouseMode(SDL_TRUE);

        lastFrame = currentFrame;
        currentFrame = SDL_GetPerformanceCounter();
        deltaTime = (float)(((currentFrame - lastFrame) * 10) / SDL_GetPerformanceFrequency());
        //std::cout << "Delta Time: " << deltaTime << std::endl;

        const Uint8* keystate = SDL_GetKeyboardState(NULL);

        // Checks for keyboard input returning an input agnostic enum
        if (keystate[SDL_SCANCODE_W]) { camera.ProcessKeyboard(FORWARD, deltaTime); }
        if (keystate[SDL_SCANCODE_S]) { camera.ProcessKeyboard(BACKWARD, deltaTime); }
        if (keystate[SDL_SCANCODE_A]) { camera.ProcessKeyboard(LEFT, deltaTime); }
        if (keystate[SDL_SCANCODE_D]) { camera.ProcessKeyboard(RIGHT, deltaTime); }

        SDL_Event e;

        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
            {
                quit = true;
            }

            if (e.type == SDL_SCANCODE_SPACE)
            {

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

                std::cout << "xpos: " << xpos << "    and ypos:  " << ypos << std::endl;
                camera.ProcessMouseMovement(xpos, ypos, deltaTime);
            }

            if (e.type == SDL_MOUSEBUTTONDOWN)
            {
                // Mouse clicks are all under e.button, so have to button.button to get the specific mouse button clicked.
                if (e.button.button == SDL_BUTTON_LEFT)
                {
                    
                }
                if (e.button.button == SDL_BUTTON_RIGHT)
                {

                }
            }
        }

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Bind textures to texture units
        //glActiveTexture(GL_TEXTURE0);
        //glBindTexture(GL_TEXTURE_2D, texture);

        //ourShader.use();

        // Primarily handles camera FOV and scene depth
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        //ourShader.setMat4("projection", projection);

        // Handles the camera location along with it's movement/position around the scene
        glm::mat4 view = camera.GetViewMatrix();
        //ourShader.setMat4("view", view);

        // Lock is used to prevent the value of the weak pointer from changing whilst in use. 
        //unsigned int modelID = modelHandler->GetModel(0).lock()->getModelID();
        /*glBindVertexArray(modelID);*/
        /*for (unsigned int i = 0; i < 10; i++)
        {*/
        //glm::mat4 model = glm::mat4(1.0f);
        // Move the model to the position of the coordinates given further up
        /*model = glm::translate(model, cubePositions[i]);*/
        //model = glm::translate(model, cubePositions[0]);
        // Rotate each successive model by 20f times the number of loops
        /*float angle = 20.0f * i;*/
        //float angle = 20.0f * 0;
        // model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
        // Send the tweaked model values to the shader
        //ourShader.setMat4("model", model);
        objectHandler1->RenderObject(projection, view);

        /*glm::vec3 newPos = glm::vec3(1.0f, 1.0f, 8.0f);
        objectHandler2->MoveObject(newPos);*/
        objectHandler2->RotateObject(180.0f, 'y');
        objectHandler2->RenderObject(projection, view);

        objectHandler3->RenderObject(projection, view);

        objectHandler4->RenderObject(projection, view);

        compassObj1->RenderObject(projection, view);
        compassObj2->RenderObject(projection, view);
        compassObj3->RenderObject(projection, view);

        // Swap the preexisting buffer to the one just drawn
        SDL_GL_SwapWindow(window);


    }

    SDL_Quit();
    return 0;
}