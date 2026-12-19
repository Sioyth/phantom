#pragma once

#include <glm/glm.hpp>

namespace Phantom
{
	class Scene;
	class Shader;

	// What the renderer needs to know about the point of view. Any camera
	// (editor camera, in-game Camera component, shadow view...) can fill it.
	struct RenderView
	{
		glm::mat4 View { 1.0f };
		glm::mat4 Projection { 1.0f };
		glm::vec3 Position { 0.0f };
	};

	class Renderer
	{
		public:
			static void Init();
			static void Shutdown();

			static void SetViewport(int x, int y, int width, int height);
			static void Clear(const glm::vec4& color = glm::vec4(0.0f));

			static void RenderScene(Scene& scene, const RenderView& view);

			static Shader& DefaultShader();
	};
}
