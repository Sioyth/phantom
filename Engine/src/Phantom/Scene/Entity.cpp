#include "Entity.h"

#include <algorithm>

namespace Phantom
{
	Entity::Entity(entt::registry& registry, std::string name)
		: _name(std::move(name)), _registry(&registry), _id(registry.create())
	{
		// Every entity has a Transform. Components live in the registry's
		// pools and can move when the pool grows, so we never cache a pointer
		// to one (the old _transform pointer could dangle).
		AddComponent<Transform>();
	}

	Entity::~Entity()
	{
		if (_registry && _registry->valid(_id))
			_registry->destroy(_id);
	}

	void Entity::AddChild(Entity* child)
	{
		if (std::find(_children.begin(), _children.end(), child) == _children.end())
			_children.push_back(child);
	}

	void Entity::SetParent(Entity* parent)
	{
		_parent = parent;
	}

	void Entity::RemoveChild(Entity* child)
	{
		auto it = std::find(_children.begin(), _children.end(), child);
		if (it != _children.end())
			_children.erase(it);
	}
}
