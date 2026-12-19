#include "SceneManager.h"

namespace Phantom
{
	Scene& SceneManager::CurrentScene()
	{
		if (_currentScene == nullptr)
			AddScene("Default", Scene::CreateDefault());
		return *_currentScene;
	}

	bool SceneManager::ChangeScene(const std::string& name)
	{
		auto it = _scenes.find(name); // operator[] used to insert a null scene
		if (it == _scenes.end())
			return false;
		_currentScene = it->second.get();
		return true;
	}

	Scene& SceneManager::AddScene(const std::string& name, std::unique_ptr<Scene> scene)
	{
		Scene& ref = *scene;
		_scenes[name] = std::move(scene);
		if (_currentScene == nullptr)
			_currentScene = &ref;
		return ref;
	}

	void SceneManager::Clear()
	{
		_currentScene = nullptr;
		_scenes.clear();
	}
}
