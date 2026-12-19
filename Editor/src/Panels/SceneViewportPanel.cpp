#include "SceneViewportPanel.h"

#include <cstdint>
#include <imgui/imgui.h>

namespace Phantom::Editor
{
	void SceneViewportPanel::Init(unsigned int width, unsigned int height)
	{
		_viewportSize = { static_cast<float>(width), static_cast<float>(height) };
		_sceneBuffer.Create(width, height);
	}

	void SceneViewportPanel::Shutdown()
	{
		_sceneBuffer = FrameBuffer();
	}

	void SceneViewportPanel::Render()
	{
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
		ImGui::SetNextWindowSize(ImVec2(_viewportSize.x, _viewportSize.y), ImGuiCond_FirstUseEver);
		ImGui::Begin("Scene Viewport");

		_hovered = ImGui::IsWindowHovered();

		const ImVec2 available = ImGui::GetContentRegionAvail();
		const glm::vec2 newSize = { available.x, available.y };
		if (newSize != _viewportSize && newSize.x > 0.0f && newSize.y > 0.0f)
		{
			_viewportSize = newSize;
			_sceneBuffer.Resize(_viewportSize);
		}

		const auto textureId = static_cast<std::uintptr_t>(_sceneBuffer.ColorTexture());
		ImGui::Image(reinterpret_cast<ImTextureID>(textureId), available, ImVec2(0, 1), ImVec2(1, 0));

		ImGui::End();
		ImGui::PopStyleVar();
	}
}
