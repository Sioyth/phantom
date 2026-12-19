#include "Application.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Phantom/Core/Input.h"
#include "Phantom/Core/Paths.h"
#include "Phantom/Core/Time.h"
#include "Phantom/ImGui/ImGuiLayer.h"
#include "Phantom/Renderer/Renderer.h"

namespace Phantom
{
	Application* Application::_instance = nullptr;

	Application::Application(const ApplicationSpecification& specification)
		: _specification(specification)
	{
		PH_ASSERT(_instance == nullptr, "Only one Application may exist");
		_instance = this;

		Paths::Init(_specification.CommandLineArgs.Count > 0 ? _specification.CommandLineArgs.Args[0] : nullptr);

		WindowSpecification windowSpec;
		windowSpec.Title = _specification.Name;
		windowSpec.Width = _specification.Width;
		windowSpec.Height = _specification.Height;
		windowSpec.VSync = _specification.VSync;
		_window = std::make_unique<Window>(windowSpec);

		Input::SetWindow(_window->Handle());
		Renderer::Init();

		_imguiLayer = std::make_unique<ImGuiLayer>(*_window);
	}

	Application::~Application()
	{
		// Layers may own GPU resources, so tear them down while the GL
		// context is still alive, then ImGui, then the window/context itself.
		_layerStack.Clear();
		_imguiLayer.reset();
		Renderer::Shutdown();
		_window.reset();
		_instance = nullptr;
	}

	Application& Application::Get()
	{
		PH_ASSERT(_instance != nullptr, "Application has not been created");
		return *_instance;
	}

	void Application::Close()
	{
		_running = false;
	}

	void Application::Run()
	{
		_lastFrameTime = glfwGetTime();

		while (_running)
		{
			_window->PollEvents();
			if (_window->ShouldClose())
				break;

			const double now = glfwGetTime();
			Time::Update(now - _lastFrameTime);
			_lastFrameTime = now;
			const float dt = static_cast<float>(Time::DeltaTime());

			// Clear the default framebuffer; layers render into their own targets.
			Renderer::SetViewport(0, 0, _window->FramebufferWidth(), _window->FramebufferHeight());
			Renderer::Clear({ 0.1f, 0.1f, 0.1f, 1.0f });

			if (!_window->IsMinimized())
			{
				for (auto& layer : _layerStack)
					layer->OnUpdate(dt);
			}

			_imguiLayer->Begin();
			for (auto& layer : _layerStack)
				layer->OnImGuiRender();
			_imguiLayer->End();

			_window->SwapBuffers();
		}
	}
}
