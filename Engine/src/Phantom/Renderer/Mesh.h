#pragma once

#include <vector>
#include <glad/glad.h>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include <string>
#include "Shader.h"

namespace Phantom
{
	// TEMP MOVE THIS?
	struct Vertex
	{
		glm::vec3 position { 0.0f };
		glm::vec3 normal { 0.0f };
		glm::vec2 texCoord { 0.0f };
	};

	struct Texture
	{
		unsigned int id = 0;
		std::string type;
		std::string path;
	};

	enum class Primitive { Plane, Cube, Sphere, Cylinder };

	class Mesh
	{
	public:
		explicit Mesh(Primitive type);
		Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);
		// NOTE: copies share the same GPU buffers (no ownership yet). See
		// docs/ENGINE_REVIEW.md for the planned GPU resource handles.
		void Render(Shader& shader);

	protected:

		void Setup();
		void Cube();
		void Plane();
		std::vector<Vertex> _vertices;
		std::vector<unsigned int> _indices;
		std::vector<Texture> _textures;
		unsigned int VAO = 0, VBO = 0, EBO = 0;
	};
}

