#pragma once

#include <filesystem>
#include <string>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include "Mesh.h"

namespace Phantom
{
	class Model
	{
		public:
			explicit Model(const Mesh& mesh);
			explicit Model(const std::filesystem::path& path);
			void Render(Shader& shader);
			void AddMesh(const Mesh& mesh);
		private:

			std::filesystem::path _dir;
			std::vector<Mesh> _meshes;
			std::vector<Texture> _loadedTextures;

			void Load(const std::filesystem::path& path);
			void ProcessNode(aiNode* node, const aiScene* scene);
			Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
			static unsigned int TextureFromFile(const char* path, const std::filesystem::path& directory);
			std::vector<Texture> LoadTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName);
	};
}


