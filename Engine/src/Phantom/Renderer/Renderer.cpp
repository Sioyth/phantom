#include "Renderer.h"

#include <memory>
#include <glad/glad.h>

#include "Phantom/Core/Base.h"
#include "Phantom/Core/Paths.h"
#include "Phantom/Core/Time.h"
#include "Phantom/Renderer/Shader.h"
#include "Phantom/Scene/Components/Components.h"
#include "Phantom/Scene/Components/Transform.h"
#include "Phantom/Scene/Scene.h"

namespace Phantom
{
	namespace
	{
		struct RendererData
		{
			std::unique_ptr<Shader> DefaultShader;
		};

		std::unique_ptr<RendererData> s_data;
	}

	void Renderer::Init()
	{
		s_data = std::make_unique<RendererData>();
		s_data->DefaultShader = std::make_unique<Shader>(
			Paths::EngineAsset("shaders/default.vert"),
			Paths::EngineAsset("shaders/default.frag"));

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
	}

	void Renderer::Shutdown()
	{
		s_data.reset();
	}

	Shader& Renderer::DefaultShader()
	{
		PH_ASSERT(s_data && s_data->DefaultShader, "Renderer::Init() has not been called");
		return *s_data->DefaultShader;
	}

	void Renderer::SetViewport(int x, int y, int width, int height)
	{
		glViewport(x, y, width, height);
	}

	void Renderer::Clear(const glm::vec4& color)
	{
		glClearColor(color.r, color.g, color.b, color.a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Renderer::RenderScene(Scene& scene, const RenderView& view)
	{
		const glm::mat4 viewProjection = view.Projection * view.View;

		// First light in the scene drives the default lit shader for now.
		glm::vec3 lightPosition { 0.0f, 5.0f, 5.0f };
		glm::vec3 lightColor { 1.0f };
		auto lights = scene.Registry().view<Transform, Light>();
		for (auto entity : lights)
		{
			auto [transform, light] = lights.get<Transform, Light>(entity);
			lightPosition = transform.position();
			lightColor = light._color * light._intensity;
			break;
		}

		auto meshes = scene.Registry().view<Transform, MeshRenderer>();
		for (auto entity : meshes)
		{
			auto [transform, meshRenderer] = meshes.get<Transform, MeshRenderer>(entity);
			Shader& shader = meshRenderer._material.GetShader();

			shader.Bind();
			shader.SetMat4("mvp", viewProjection * transform.matrix());
			shader.SetMat4("model", transform.matrix());
			shader.SetFloat3("cameraPos", view.Position);
			shader.SetFloat3("_light._position", lightPosition);
			shader.SetFloat3("_light._color", lightColor);
			shader.SetFloat3("_light._ambientColor", glm::vec3(0.1f));
			shader.SetFloat("_time", static_cast<float>(Time::Elapsed()));

			meshRenderer._material.Apply();
			meshRenderer._model.Render(shader);
		}
		Shader::Unbind();
	}
}
