#pragma once

#include <map>
#include <memory>
#include <string>

#include "Phantom/Scene/Scene.h"

namespace Phantom
{
	class SceneManager
	{
		public:
			// Creates the default scene on first use.
			static Scene& CurrentScene();
			static bool ChangeScene(const std::string& name);
			static Scene& AddScene(const std::string& name, std::unique_ptr<Scene> scene = std::make_unique<Scene>());
			static void Clear();

		private:
			static inline Scene* _currentScene = nullptr;
			static inline std::map<std::string, std::unique_ptr<Scene>> _scenes;
	};
}
