#pragma once

#include <glm/glm.hpp>
#include <Phantom/Renderer/Renderer.h>

namespace Phantom::Editor
{
	// Fly camera: hold the right mouse button, WASD to move, Q/E down/up.
	class EditorCamera
	{
		public:
			explicit EditorCamera(float aspect = 16.0f / 9.0f, float fov = 50.0f);

			void Update(float dt, bool acceptInput);

			void Translate(const glm::vec3& translation) { _position += translation; }
			void SetAspectRatio(float aspect) { _aspectRatio = aspect; }

			const glm::vec3& position() const { return _position; }
			const glm::vec3& forward() const { return _forward; }

			glm::mat4 Proj() const;
			glm::mat4 View() const;
			RenderView GetRenderView() const { return { View(), Proj(), _position }; }

		private:
			void UpdateDirections();

			float _fov;
			float _speed = 5.0f;
			float _sensitivity = 0.1f;
			float _aspectRatio;
			float _yaw = -90.0f;
			float _pitch = 0.0f;

			glm::vec3 _up { 0.0f, 1.0f, 0.0f };
			glm::vec3 _right { 1.0f, 0.0f, 0.0f };
			glm::vec3 _forward { 0.0f, 0.0f, -1.0f };
			glm::vec3 _position { 0.0f };

			glm::vec2 _lastMouse { 0.0f };
			bool _rotating = false;
	};
}
