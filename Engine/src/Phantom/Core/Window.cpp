#include "Window.h"

#include <stdexcept>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Phantom/Core/Base.h"

namespace Phantom
{
	namespace
	{
		void GlfwErrorCallback(int error, const char* description)
		{
			PH_LOG_ERROR("GLFW error %d: %s", error, description);
		}

#ifdef PH_DEBUG
		void GLAPIENTRY OpenGLDebugCallback(GLenum, GLenum type, GLuint, GLenum severity, GLsizei, const GLchar* message, const void*)
		{
			if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
				return;
			if (type == GL_DEBUG_TYPE_ERROR)
				PH_LOG_ERROR("OpenGL: %s", message);
			else
				PH_LOG_WARN("OpenGL: %s", message);
		}
#endif
	}

	Window::Window(const WindowSpecification& specification)
		: _specification(specification)
	{
		glfwSetErrorCallback(GlfwErrorCallback);
		if (!glfwInit())
			throw std::runtime_error("Failed to initialise GLFW");

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef PH_DEBUG
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif
#ifdef __APPLE__
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

		_window = glfwCreateWindow(static_cast<int>(_specification.Width), static_cast<int>(_specification.Height),
			_specification.Title.c_str(), nullptr, nullptr);
		if (_window == nullptr)
		{
			glfwTerminate();
			throw std::runtime_error("Failed to create GLFW window (is OpenGL 4.6 available?)");
		}

		glfwMakeContextCurrent(_window);

		if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
		{
			glfwDestroyWindow(_window);
			glfwTerminate();
			throw std::runtime_error("Failed to initialise GLAD");
		}

		PH_LOG_INFO("OpenGL %s | %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)),
			reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

#ifdef PH_DEBUG
		int flags = 0;
		glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
		if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
		{
			glEnable(GL_DEBUG_OUTPUT);
			glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
			glDebugMessageCallback(OpenGLDebugCallback, nullptr);
		}
#endif

		SetVSync(_specification.VSync);
	}

	Window::~Window()
	{
		// GLFW owns the window memory: it must be released with
		// glfwDestroyWindow, never delete.
		if (_window)
			glfwDestroyWindow(_window);
		glfwTerminate();
	}

	void Window::PollEvents()
	{
		glfwPollEvents();
	}

	void Window::SwapBuffers()
	{
		glfwSwapBuffers(_window);
	}

	void Window::SetVSync(bool enabled)
	{
		_specification.VSync = enabled;
		glfwSwapInterval(enabled ? 1 : 0);
	}

	bool Window::ShouldClose() const
	{
		return glfwWindowShouldClose(_window);
	}

	bool Window::IsMinimized() const
	{
		return FramebufferWidth() == 0 || FramebufferHeight() == 0;
	}

	int Window::Width() const
	{
		int w = 0, h = 0;
		glfwGetWindowSize(_window, &w, &h);
		return w;
	}

	int Window::Height() const
	{
		int w = 0, h = 0;
		glfwGetWindowSize(_window, &w, &h);
		return h;
	}

	int Window::FramebufferWidth() const
	{
		int w = 0, h = 0;
		glfwGetFramebufferSize(_window, &w, &h);
		return w;
	}

	int Window::FramebufferHeight() const
	{
		int w = 0, h = 0;
		glfwGetFramebufferSize(_window, &w, &h);
		return h;
	}
}
