#include "Input.h"

#include <GLFW/glfw3.h>

namespace Phantom
{
	GLFWwindow* Input::_window = nullptr;

	bool Input::IsKeyDown(int key)
	{
		return glfwGetKey(_window, key) == GLFW_PRESS;
	}

	bool Input::IsMouseButtonDown(int button)
	{
		return glfwGetMouseButton(_window, button) == GLFW_PRESS;
	}

	glm::vec2 Input::GetMousePosition()
	{
		double x = 0.0, y = 0.0;
		glfwGetCursorPos(_window, &x, &y);
		return { static_cast<float>(x), static_cast<float>(y) };
	}
}
