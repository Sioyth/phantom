#pragma once

#include <glm/vec2.hpp>

struct GLFWwindow;

namespace Phantom
{
	// Polling input API. Key and button codes are currently GLFW's
	// (GLFW_KEY_W, GLFW_MOUSE_BUTTON_RIGHT...).
	class Input
	{
		public:
			static bool IsKeyDown(int key);
			static bool IsMouseButtonDown(int button);
			static glm::vec2 GetMousePosition();

		private:
			static void SetWindow(GLFWwindow& window) { _window = &window; }
			static GLFWwindow* _window;

			friend class Application;
	};
}
