#pragma once

#include <Phantom/Core/Layer.h>

#include "EditorCamera.h"
#include "Panels/SceneHierarchyPanel.h"
#include "Panels/SceneViewportPanel.h"
#include "Panels/ShaderGraphPanel.h"

namespace Phantom::Editor
{
	class EditorLayer final : public Layer
	{
		public:
			EditorLayer();

			void OnAttach() override;
			void OnDetach() override;
			void OnUpdate(float dt) override;
			void OnImGuiRender() override;

		private:
			EditorCamera _editorCamera;
			SceneViewportPanel _viewportPanel;
			SceneHierarchyPanel _hierarchyPanel;
			ShaderGraphPanel _shaderGraphPanel;
			bool _shaderGraphApplied = false;
	};
}
