#pragma once

#include <memory>
#include <string>
#include <vector>
#include <entt/entt.hpp>

#include "Phantom/Scene/Entity.h"

namespace Phantom
{
	class Scene
	{
		public:
			Scene() = default;
			~Scene();

			Scene(const Scene&) = delete;
			Scene& operator=(const Scene&) = delete;

			// A small default scene (cube, floor, light) to have something on screen.
			static std::unique_ptr<Scene> CreateDefault();

			void Update(float dt);

			Entity& CreateEntity(const std::string& name = "Empty Entity");
			Entity* FindEntity(const std::string& name);

			std::vector<std::unique_ptr<Entity>>& Entities() { return _entities; }
			entt::registry& Registry() { return _registry; }

		private:
			// Declared first so it is destroyed last: entities unregister
			// themselves from it in their destructors.
			entt::registry _registry;
			std::vector<std::unique_ptr<Entity>> _entities;
	};
}
