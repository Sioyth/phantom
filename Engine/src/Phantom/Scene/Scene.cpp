#include "Scene.h"

#include "Phantom/Renderer/Mesh.h"
#include "Phantom/Renderer/Model.h"
#include "Phantom/Scene/Components/Components.h"

namespace Phantom
{
	Scene::~Scene()
	{
		_entities.clear();
	}

	std::unique_ptr<Scene> Scene::CreateDefault()
	{
		auto scene = std::make_unique<Scene>();

		Entity& cube = scene->CreateEntity("Cube");
		auto& cubeRenderer = cube.AddComponent<MeshRenderer>(Model(Mesh(Primitive::Cube)));
		cubeRenderer._material.SetColor(glm::vec3(1.0f, 0.0f, 0.0f));

		Entity& floor = scene->CreateEntity("Floor");
		floor.transform().Scale(glm::vec3(10.0f));
		floor.AddComponent<MeshRenderer>(Model(Mesh(Primitive::Plane)));

		Entity& light = scene->CreateEntity("Light");
		light.transform().Translate(glm::vec3(0.0f, 1.0f, 2.0f));
		light.AddComponent<Light>(glm::vec3(1.0f, 0.0f, 1.0f));

		return scene;
	}

	void Scene::Update(float /*dt*/)
	{
		// Gameplay systems (scripts, physics, animation...) will run here.
	}

	Entity& Scene::CreateEntity(const std::string& name)
	{
		_entities.push_back(std::make_unique<Entity>(_registry, name));
		return *_entities.back();
	}

	Entity* Scene::FindEntity(const std::string& name)
	{
		for (auto& entity : _entities)
			if (entity->Name() == name)
				return entity.get();
		return nullptr;
	}
}
