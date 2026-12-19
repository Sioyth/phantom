#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <utility>

#include "Phantom/Core/Base.h"
#include "Phantom/Core/LayerStack.h"
#include "Phantom/Core/Window.h"

namespace Phantom
{
	class ImGuiLayer;

	struct ApplicationCommandLineArgs
	{
		int Count = 0;
		char** Args = nullptr;
	};

	struct ApplicationSpecification
	{
		std::string Name = "Phantom";
		unsigned int Width = 1280;
		unsigned int Height = 800;
		bool VSync = true;
		ApplicationCommandLineArgs CommandLineArgs;
	};

	// The engine owns the main loop. A client (the editor, a game runtime, a
	// test harness...) derives from Application and pushes its own layers.
	class Application
	{
		public:
			explicit Application(const ApplicationSpecification& specification);
			virtual ~Application();

			Application(const Application&) = delete;
			Application& operator=(const Application&) = delete;

			void Run();
			void Close();

			template<typename T, typename... Args>
			T& PushLayer(Args&&... args)
			{
				static_assert(std::is_base_of_v<Layer, T>, "T must derive from Phantom::Layer");
				return static_cast<T&>(_layerStack.PushLayer(std::make_unique<T>(std::forward<Args>(args)...)));
			}

			template<typename T, typename... Args>
			T& PushOverlay(Args&&... args)
			{
				static_assert(std::is_base_of_v<Layer, T>, "T must derive from Phantom::Layer");
				return static_cast<T&>(_layerStack.PushOverlay(std::make_unique<T>(std::forward<Args>(args)...)));
			}

			Window& GetWindow() { return *_window; }
			const ApplicationSpecification& Specification() const { return _specification; }

			static Application& Get();

		private:
			ApplicationSpecification _specification;
			std::unique_ptr<Window> _window;
			std::unique_ptr<ImGuiLayer> _imguiLayer;
			LayerStack _layerStack;
			double _lastFrameTime = 0.0;
			bool _running = true;

			static Application* _instance;
	};

	// Implemented by the client (see EntryPoint.h).
	std::unique_ptr<Application> CreateApplication(ApplicationCommandLineArgs args);
}
