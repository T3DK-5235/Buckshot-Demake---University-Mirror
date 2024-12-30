
#include "Camera.h"
#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/ext.hpp"
#include "glm/gtx/string_cast.hpp"

namespace EngineCore
{
	const float YAW = -90.0f;
	const float PITCH = 0.0f;
	const float SPEED = 2.5f;
	const float SENSITIVITY = 0.1f;

	glm::vec3 position;
	glm::vec3 up;
	float yaw;
	float pitch;
	//Camera::Camera() {};

	Camera::Camera()
	{
		position = glm::vec3(0.0f, 0.0f, 0.0f);
		up = glm::vec3(0.0f, 1.0f, 0.0f);
		yaw = YAW;
		pitch = PITCH;

		MovementSpeed = SPEED;
		MouseSensitivity = SENSITIVITY;
		//Front = glm::vec3(0.0f, 0.0f, -1.0f);
		Front = glm::vec3(0.0f, 0.0f, 3.0f);

		std::cout << "Is this constructor run" << std::endl;

		Position = position;
		WorldUp = up;
		Yaw = yaw;
		Pitch = pitch;
		updateCameraVectors();
	}

	/*Camera::Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY)
	{
		Position = glm::vec3(posX, posY, posZ);
		WorldUp = glm::vec3(upX, upY, upZ);
		Yaw = yaw;
		Pitch = pitch;
		updateCameraVectors();
	}*/

	Camera::~Camera() {};

	glm::mat4 Camera::CreateProdMatrix()
	{
		//										FOV                        grab from window manager    z index(near plane, far plane)
		glm::mat4 prodMatrix = glm::perspective(glm::radians(60.0f), (float)(900 / 900), 0.01f, 100.0f);
		//Bind to shader
		return prodMatrix;
	}

	glm::mat4 Camera::GetViewMatrix()
	{
		std::cout << "Position Value" << glm::to_string(Position) << std::endl;
		std::cout << "Front Value" << glm::to_string(Front) << std::endl;
		//std::cout << "Position Value" << glm::to_string(Position) << std::endl;
		return glm::lookAt(Position, Position + Front, Up);
	}

	void Camera::ProcessKeyState(float deltaTime, Camera_Movement movementDirection)
	{
		float velocity = MovementSpeed * deltaTime;
		std::cout << "Velocity" << velocity << std::endl;
		switch (movementDirection) {
		case FORWARD:
			std::cout << "Pressed W" << std::endl;
			Position += Front * velocity;
			break;
		case BACKWARD:
			std::cout << "Pressed S" << std::endl;
			Position -= Front * velocity;
			break;
		case LEFT:
			std::cout << "Pressed A" << std::endl;
			Position -= Right * velocity;
			break;
		case RIGHT:
			std::cout << "Pressed D" << std::endl;
			Position += Right * velocity;
			break;
		}
	}

	void Camera::ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
	{
		xoffset *= MouseSensitivity;
		yoffset *= MouseSensitivity;

		Yaw += xoffset;
		Pitch += yoffset;

		// make sure that when pitch is out of bounds, screen doesn't get flipped
		if (constrainPitch)
		{
			if (Pitch > 89.0f)
				Pitch = 89.0f;
			if (Pitch < -89.0f)
				Pitch = -89.0f;
		}

		// update Front, Right and Up Vectors using the updated Euler angles
		updateCameraVectors();
	}

	void Camera::updateCameraVectors()
	{
		// calculate the new Front vector
		glm::vec3 front;
		front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
		front.y = sin(glm::radians(Pitch));
		front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
		Front = glm::normalize(front);
		// also re-calculate the Right and Up vector
		Right = glm::normalize(glm::cross(Front, WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
		Up = glm::normalize(glm::cross(Right, Front));
	}
}