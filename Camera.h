#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

// Defines several possible options for camera movement. Used as abstraction to stay away from window-system specific input methods
// Decouple is used here to enter free flying camera movement
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    DECOUPLE
};

// Default camera values
const float YAW = -90.0f;
const float PITCH = 0.0f;
const float SPEED = 2.0f;
const float SENSITIVITY = 0.1f;
const float ZOOM = 45.0f;

namespace EngineCore
{
    class Camera
    {
    public:
        // Camera position axis
        glm::vec3 Position;
        glm::vec3 Front;
        glm::vec3 Up;
        glm::vec3 Right;
        glm::vec3 WorldUp;
        
        // Euler Angles
        float Yaw;
        float Pitch;

        // Additional Options
        float MovementSpeed;
        float MouseSensitivity;
        float Zoom;

        bool freeFlight;

        //Constructors in header due to numerous errors regarding initialization if they aren't 
        Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
        {
            Position = position;
            WorldUp = up;
            Yaw = yaw;
            Pitch = pitch;

            freeFlight = false;

            updateCameraVectors();
        }

        glm::mat4 GetViewMatrix();

        // Process various user input methods
        void ProcessKeyboard(Camera_Movement direction, float deltaTime);
        void ProcessMouseMovement(float xoffset, float yoffset, float deltaTime);
        void ProcessMouseScroll(float yoffset);

    private:
        // Calculates the front vector
        void updateCameraVectors();
    };
}

