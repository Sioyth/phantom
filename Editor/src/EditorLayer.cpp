#include "EditorLayer.h"

#include <imgui/imgui.h>
#include <Phantom/Renderer/Renderer.h>
#include <Phantom/Scene/Components/Components.h>
#include <Phantom/Scene/SceneManager.h>

namespace Phantom::Editor
{
	EditorLayer::EditorLayer()
		: Layer("EditorLayer")
	{
	}

	void EditorLayer::OnAttach()
	{
		_viewportPanel.Init(800, 600);
		_editorCamera.Translate(glm::vec3(0.0f, 1.0f, 10.0f));
		SceneManager::CurrentScene();
	}

	void EditorLayer::OnDetach()
	{
		// Release GPU resources while the GL context is still alive.
		SceneManager::Clear();
		_viewportPanel.Shutdown();
		_shaderGraphPanel.Shutdown();
	}

	void EditorLayer::OnUpdate(float dt)
	{
		Scene& scene = SceneManager::CurrentScene();

		// Once the shader graph has compiled a shader, preview it on the floor.
		if (!_shaderGraphApplied)
		{
			if (Shader* graphShader = _shaderGraphPanel.CompiledShader())
			{
				if (Entity* floor = scene.FindEntity("Floor"); floor && floor->HasComponent<MeshRenderer>())
					floor->GetComponent<MeshRenderer>()._material.SetShader(graphShader);
				_shaderGraphApplied = true;
			}
		}

		_editorCamera.SetAspectRatio(_viewportPanel.AspectRatio());
		_editorCamera.Update(dt, _viewportPanel.IsHovered());

		_viewportPanel.BindFrameBuffer();
		Renderer::Clear(glm::vec4(0.3f, 0.3f, 0.3f, 1.0f));
		Renderer::RenderScene(scene, _editorCamera.GetRenderView());
		_viewportPanel.UnbindFrameBuffer();

		scene.Update(dt);
	}

	void EditorLayer::OnImGuiRender()
	{
		ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());

		Scene& scene = SceneManager::CurrentScene();
		_viewportPanel.Render();
		_hierarchyPanel.Render(scene);
		_shaderGraphPanel.Render();
	}
}
