#include "SceneHierarchyPanel.h"

#include <imgui/imgui.h>

namespace Phantom::Editor
{
	namespace
	{
		bool IsAncestor(Entity* candidate, Entity* entity)
		{
			for (Entity* p = entity; p != nullptr; p = p->Parent())
				if (p == candidate)
					return true;
			return false;
		}
	}

	void SceneHierarchyPanel::Render(Scene& scene)
	{
		ImGui::Begin("Hierarchy");
		for (auto& entity : scene.Entities())
		{
			// Children are drawn by their parent.
			if (entity->Parent() == nullptr)
				DrawEntity(*entity);
		}

		if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered())
			_selected = nullptr;

		ImGui::End();
	}

	void SceneHierarchyPanel::DrawEntity(Entity& entity)
	{
		ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;
		if (entity.Children().empty())
			flags |= ImGuiTreeNodeFlags_Leaf;
		if (&entity == _selected)
			flags |= ImGuiTreeNodeFlags_Selected;

		// Use the entity's address as the ImGui ID so equal names don't collide.
		const bool open = ImGui::TreeNodeEx(static_cast<void*>(&entity), flags, "%s", entity.Name().c_str());

		if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
			_selected = &entity;

		HandleDragDrop(entity);

		if (open)
		{
			// Copy: drag-and-drop can modify the list while iterating.
			const auto children = entity.Children();
			for (Entity* child : children)
				DrawEntity(*child);
			ImGui::TreePop();
		}
	}

	void SceneHierarchyPanel::HandleDragDrop(Entity& entity)
	{
		if (ImGui::BeginDragDropSource())
		{
			Entity* payload = &entity;
			ImGui::SetDragDropPayload("PHANTOM_ENTITY", &payload, sizeof(Entity*));
			ImGui::TextUnformatted(entity.Name().c_str());
			ImGui::EndDragDropSource();
		}

		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("PHANTOM_ENTITY"))
			{
				Entity* dropped = *static_cast<Entity* const*>(payload->Data);
				// Refuse to parent an entity to itself or to one of its own descendants.
				if (!IsAncestor(dropped, &entity))
				{
					if (dropped->Parent())
						dropped->Parent()->RemoveChild(dropped);
					entity.AddChild(dropped);
					dropped->SetParent(&entity);
				}
			}
			ImGui::EndDragDropTarget();
		}
	}
}
