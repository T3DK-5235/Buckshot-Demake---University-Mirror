#pragma once
#include "glm/gtc/matrix_transform.hpp"
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <GL/glew.h>

namespace EngineCore
{
    

    class Camera
    {
    public:
        Camera();
        //Camera(float, float, float, float, float, float, float, float);
        ~Camera();

        enum Camera_Movement
        {
            FORWARD,
            BACKWARD,
            LEFT,
            RIGHT
        };

        // camera Attributes
        glm::vec3 Position;
        glm::vec3 Front;
        glm::vec3 Up;
        glm::vec3 Right;
        glm::vec3 WorldUp;
        // euler Angles
        float Yaw;
        float Pitch;
        // camera options
        float MovementSpeed;
        float MouseSensitivity;

        void ProcessKeyState(float, Camera_Movement);

        glm::mat4 CreateProdMatrix();

        void updateCameraVectors();
        glm::mat4 GetViewMatrix();

        void ProcessMouseMovement(float, float, GLboolean);
    };
}
