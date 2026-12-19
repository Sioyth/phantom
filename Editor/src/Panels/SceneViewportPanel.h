#pragma once

#include <glm/vec2.hpp>
#include <Phantom/Renderer/FrameBuffer.h>

namespace Phantom::Editor
{
	// Shows the scene, rendered off-screen, inside a dockable ImGui window.
	class SceneViewportPanel
	{
		public:
			void Init(unsigned int width, unsigned int height);
			void Shutdown();
			void Render();

			void BindFrameBuffer() const { _sceneBuffer.Bind(); }
			void UnbindFrameBuffer() const { FrameBuffer::Unbind(); }

			const glm::vec2& Size() const { return _viewportSize; }
			float AspectRatio() const { return _sceneBuffer.AspectRatio(); }
			bool IsHovered() const { return _hovered; }

		private:
			glm::vec2 _viewportSize { 0.0f };
			FrameBuffer _sceneBuffer;
			bool _hovered = false;
	};
}
