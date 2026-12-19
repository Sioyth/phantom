#pragma once

#include <glm/vec3.hpp>
#include "Shader.h"

namespace Phantom
{
	class Material
	{
		public:
			Material();

			// Uploads the material parameters to the bound shader.
			void Apply();

			Shader& GetShader() { return *_shader; }
			void SetShader(Shader* shader);
			void SetColor(const glm::vec3& color) { _color = color; }
			const glm::vec3& Color() const { return _color; }

		private:
			Shader* _shader = nullptr; // Not owned.
			glm::vec3 _color { 1.0f };
			float _ambientReflectance = 1.0f;
			float _diffuseReflectance = 0.5f;
			float _specularReflectance = 0.7f;
			float _specularExponent = 20.0f;
	};
}
