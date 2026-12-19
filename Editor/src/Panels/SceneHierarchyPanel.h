#pragma once

#include <Phantom/Scene/Entity.h>
#include <Phantom/Scene/Scene.h>

namespace Phantom::Editor
{
	class SceneHierarchyPanel
	{
		public:
			void Render(Scene& scene);
			Entity* Selected() const { return _selected; }

		private:
			void DrawEntity(Entity& entity);
			void HandleDragDrop(Entity& entity);

			Entity* _selected = nullptr;
	};
}
