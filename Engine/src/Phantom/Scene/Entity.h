#pragma once

#include <string>
#include <utility>
#include <vector>
#include <entt/entt.hpp>

#include "Phantom/Scene/Components/Transform.h"

namespace Phantom
{
	// Thin, scene-owned wrapper around an EnTT entity plus hierarchy links.
	class Entity
	{
		public:
			Entity(entt::registry& registry, std::string name = "Empty Entity");
			~Entity();

			Entity(const Entity&) = delete;
			Entity& operator=(const Entity&) = delete;

			Transform& transform() { return GetComponent<Transform>(); }

			void AddChild(Entity* child);
			void RemoveChild(Entity* child);
			void SetParent(Entity* parent);

			entt::entity Handle() const { return _id; }
			std::string& Name() { return _name; }
			Entity* Parent() { return _parent; }
			std::vector<Entity*>& Children() { return _children; }

			template<typename Component> bool HasComponent() const;
			template<typename Component, typename... Args> Component& AddComponent(Args&&... args);
			template<typename Component> Component& GetComponent();
			template<typename Component> void RemoveComponent();

			explicit operator bool() const { return _id != entt::null; }

		private:
			std::string _name;
			Entity* _parent = nullptr;
			entt::registry* _registry = nullptr;
			std::vector<Entity*> _children;
			entt::entity _id = entt::null;
	};

	template<typename Component>
	bool Entity::HasComponent() const
	{
		return _registry->all_of<Component>(_id);
	}

	template<typename Component, typename... Args>
	Component& Entity::AddComponent(Args&&... args)
	{
		return _registry->emplace<Component>(_id, std::forward<Args>(args)...);
	}

	template<typename Component>
	Component& Entity::GetComponent()
	{
		return _registry->get<Component>(_id);
	}

	template<typename Component>
	void Entity::RemoveComponent()
	{
		_registry->remove<Component>(_id);
	}
}
