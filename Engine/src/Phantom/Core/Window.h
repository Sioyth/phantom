#pragma once

#include <string>

struct GLFWwindow;

namespace Phantom
{
	struct WindowSpecification
	{
		std::string Title = "Phantom";
		unsigned int Width = 1280;
		unsigned int Height = 800;
		bool VSync = true;
	};

	// Owns the native window and the OpenGL context.
	class Window
	{
		public:
			explicit Window(const WindowSpecification& specification);
			~Window();

			Window(const Window&) = delete;
			Window& operator=(const Window&) = delete;

			void PollEvents();
			void SwapBuffers();
			void SetVSync(bool enabled);

			bool ShouldClose() const;
			bool IsMinimized() const;

			int Width() const;
			int Height() const;
			int FramebufferWidth() const;
			int FramebufferHeight() const;

			GLFWwindow& Handle() { return *_window; }

		private:
			GLFWwindow* _window = nullptr;
			WindowSpecification _specification;
	};
}
