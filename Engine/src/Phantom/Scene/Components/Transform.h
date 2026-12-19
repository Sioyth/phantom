#pragma once
#include <glm/glm.hpp>
namespace Phantom 
{
	struct Transform
	{
		public:
	
			Transform();
			Transform(const Transform& other) = default;
			Transform& operator=(const Transform& other) = default;

			void Scale(const glm::vec3& scale);
			void Rotate(const glm::vec3& axis, const float& angle);
			void Translate(const glm::vec3& translation);

			// Returned by value: these are computed, so a reference would dangle.
			glm::vec3 up() const;
			glm::vec3 right() const;
			glm::vec3 forward() const;
			void LookAt(glm::vec3 forward);
			const glm::vec3& scale() const { return _scale; }
			const glm::mat4& matrix() const { return _matrix; }
			const glm::vec3& rotation() const { return _rotation; }
			const glm::vec3& position() const { return _position; }

		private:
			glm::vec3 _scale;
			glm::mat4 _matrix;
			glm::vec3 _position;
			glm::vec3 _rotation;
	};
}
