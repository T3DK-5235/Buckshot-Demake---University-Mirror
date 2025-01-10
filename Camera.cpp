#include "Camera.h"

namespace EngineCore 
{

    // returns the view matrix calculated using Euler Angles and the LookAt Matrix
    glm::mat4 Camera::GetViewMatrix()
    {
        return glm::lookAt(Position, Position + Front, Up);
    }

    // processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
    void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
    {
        if (direction == DECOUPLE) { freeFlight = true;  }

        if (freeFlight == true)
        {
            float velocity = MovementSpeed * deltaTime;
            if (direction == FORWARD) { Position += Front * velocity; }
            if (direction == BACKWARD) { Position -= Front * velocity; }
            if (direction == LEFT) { Position -= Right * velocity; }
            if (direction == RIGHT) { Position += Right * velocity; }
                 
        }
    }

    // Processes input received from a mouse input system. Expects the offset value in both the x and y direction.
    void Camera::ProcessMouseMovement(float xoffset, float yoffset, float deltaTime)
    {
        xoffset *= MouseSensitivity;
        yoffset *= (MouseSensitivity * -1);

        Yaw += xoffset;
        Pitch += yoffset;
        
        // During normal gameplay
        if (freeFlight == false) 
        {
            // Stops the player from looking too far down or up and revealing things they shouldn't see.
            if (Pitch > 2.0f) { Pitch = 2.0f; }
            if (Pitch < -10.0f) { Pitch = -10.0f; }

            // Does the same for sideways camera movment
            // Values used are large, as the camera is rotated 180 degrees
            if (Yaw > 290.0f) { Yaw = 290.0f; }
            if (Yaw < 250.0f) { Yaw = 250.0f; }
        }
        else
        {
            // Still have to constrain pitch when in free flight to prevent camera inversion when mouse moves too far
            if (Pitch > 89.0f) { Pitch = 89.0f; }
            if (Pitch < -89.0f) { Pitch = -89.0f; }
        }
        

        // Update front, right and upwards vectors
        updateCameraVectors();
    }

    // Currently unused due to perspective based object positioning being ruined if it is.
    void Camera::ProcessMouseScroll(float yoffset)
    {
        Zoom -= (float)yoffset;
        if (Zoom < 1.0f) { Zoom = 1.0f; }
        if (Zoom > 45.0f) { Zoom = 45.0f; }
    }

    // calculates the front vector from the Camera's (updated) Euler Angles
    void Camera::updateCameraVectors()
    {
        // Calculate the new front vector
        glm::vec3 front;

        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);

        // Use the new front vector
        Right = glm::normalize(glm::cross(Front, WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
        Up = glm::normalize(glm::cross(Right, Front));
    }
}