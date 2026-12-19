#include "EditorCamera.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>
#include <Phantom/Core/Input.h>

namespace Phantom::Editor
{
	EditorCamera::EditorCamera(float aspect, float fov)
		: _fov(fov), _aspectRatio(aspect)
	{
		UpdateDirections();
	}

	// Returned by value: returning a reference to a temporary dangled.
	glm::mat4 EditorCamera::Proj() const
	{
		return glm::perspective(glm::radians(_fov), _aspectRatio, 0.1f, 100.0f);
	}

	glm::mat4 EditorCamera::View() const
	{
		return glm::lookAt(_position, _position + _forward, _up);
	}

	void EditorCamera::Update(float dt, bool acceptInput)
	{
		if (!Input::IsMouseButtonDown(GLFW_MOUSE_BUTTON_RIGHT) || (!acceptInput && !_rotating))
		{
			_rotating = false;
			return;
		}

		const glm::vec2 mouse = Input::GetMousePosition();
		if (!_rotating)
		{
			// Start of a drag: don't jump by the distance moved since the last drag.
			_lastMouse = mouse;
			_rotating = true;
		}

		const float step = _speed * dt;
		if (Input::IsKeyDown(GLFW_KEY_W)) Translate(_forward * step);
		if (Input::IsKeyDown(GLFW_KEY_S)) Translate(-_forward * step);
		if (Input::IsKeyDown(GLFW_KEY_A)) Translate(-_right * step);
		if (Input::IsKeyDown(GLFW_KEY_D)) Translate(_right * step);
		if (Input::IsKeyDown(GLFW_KEY_Q)) Translate(-_up * step);
		if (Input::IsKeyDown(GLFW_KEY_E)) Translate(_up * step);

		const glm::vec2 delta = (mouse - _lastMouse) * _sensitivity;
		_lastMouse = mouse;

		_yaw += delta.x;
		_pitch = std::clamp(_pitch - delta.y, -89.0f, 89.0f);

		UpdateDirections();
	}

	void EditorCamera::UpdateDirections()
	{
		glm::vec3 direction;
		direction.x = std::cos(glm::radians(_yaw)) * std::cos(glm::radians(_pitch));
		direction.y = std::sin(glm::radians(_pitch));
		direction.z = std::sin(glm::radians(_yaw)) * std::cos(glm::radians(_pitch));
		_forward = glm::normalize(direction);

		const glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
		_right = glm::normalize(glm::cross(_forward, worldUp));
		_up = glm::cross(_right, _forward);
	}
}
