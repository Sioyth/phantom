#include "Model.h"

#include <assimp/postprocess.h>
#include <cstring>
#include "Phantom/Core/Base.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace Phantom
{
	Model::Model(const Mesh& mesh)
	{
		_meshes.push_back(mesh);
	}

	Model::Model(const std::filesystem::path& path)
	{
		Load(path);
	}

	void Model::Render(Shader& shader)
	{
		for (unsigned int i = 0; i < _meshes.size(); i++)
			_meshes[i].Render(shader);
	}

	void Model::AddMesh(const Mesh& mesh)
	{
		_meshes.push_back(mesh);
	}

	void Model::Load(const std::filesystem::path& path)
	{
		Assimp::Importer importer;
		const aiScene* scene = importer.ReadFile(path.string(), aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs);

		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
		{
			PH_LOG_ERROR("Assimp failed to load '%s': %s", path.string().c_str(), importer.GetErrorString());
			return;
		}

		_dir = path.parent_path(); // portable, was split on '\\' only
		ProcessNode(scene->mRootNode, scene);
	}

	void Model::ProcessNode(aiNode* node, const aiScene* scene)
	{

		for (unsigned int i = 0; i < node->mNumMeshes; i++)
		{
			aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
			_meshes.push_back(ProcessMesh(mesh, scene));
		}

		for (unsigned int i = 0; i < node->mNumChildren; i++)
		{
			ProcessNode(node->mChildren[i], scene);
		}
	}

	Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene* scene)
	{

		std::vector<Vertex> vertices;
		std::vector<unsigned int> indices;
		std::vector<Texture> textures;

		// Process Vertices
		for (unsigned int i = 0; i < mesh->mNumVertices; i++)
		{
			Vertex vertex;
			vertex.position.x = mesh->mVertices[i].x;
			vertex.position.y = mesh->mVertices[i].y;
			vertex.position.z = mesh->mVertices[i].z;

			if (mesh->HasNormals())
			{
				vertex.normal.x = mesh->mNormals[i].x;
				vertex.normal.y = mesh->mNormals[i].y;
				vertex.normal.z = mesh->mNormals[i].z;
			}

			// Check if mesh has textures
			if (mesh->mTextureCoords[0])
			{
				vertex.texCoord.x = mesh->mTextureCoords[0][i].x;
				vertex.texCoord.y = mesh->mTextureCoords[0][i].y;
			}
			else
				vertex.texCoord = glm::vec2(0.0f);

			vertices.push_back(vertex);
		}

		//Process indices
		for (unsigned int i = 0; i < mesh->mNumFaces; i++)
		{
			aiFace face = mesh->mFaces[i];
			// retrieve all indices of the face and store them in the indices vector
			for (unsigned int j = 0; j < face.mNumIndices; j++)
				indices.push_back(face.mIndices[j]);
		}

		//Process Textures
		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

		// Diffuse
		std::vector<Texture> diffuseMaps = LoadTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
		textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

		// Specular
		std::vector<Texture> specularMaps = LoadTextures(material, aiTextureType_SPECULAR, "texture_specular");
		textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());

		return Mesh(vertices, indices, textures);
	}

	std::vector<Texture> Model::LoadTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName)
	{
		std::vector<Texture> textures;
		for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
		{
			aiString str;
			mat->GetTexture(type, i, &str);
			bool skip = false;

			// If the texture is already loaded, skip the load.
			for (unsigned int j = 0; j < _loadedTextures.size(); j++)
			{
				if (std::strcmp(_loadedTextures[j].path.data(), str.C_Str()) == 0)
				{
					textures.push_back(_loadedTextures[j]); // a texture with the same filepath has already been loaded, continue to next one. (optimization)
					skip = true;
					break;
				}
			}

			if (!skip)
			{
				Texture texture;
				texture.id = TextureFromFile(str.C_Str(), _dir);
				texture.type = typeName;
				texture.path = str.C_Str();
				textures.push_back(texture);
				_loadedTextures.push_back(texture); // store it as texture loaded for entire model, to ensure we won't unnecesery load duplicate textures.
			}

		}
		return textures;
	}

	unsigned int Model::TextureFromFile(const char* path, const std::filesystem::path& directory)
	{
		const std::string filename = (directory / path).string();

		unsigned int textureID;
		glGenTextures(1, &textureID);

		int width, height, nrComponents;
		unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);

		if (data)
		{
			GLenum format = GL_RGB;
			if (nrComponents == 1)
				format = GL_RED;
			else if (nrComponents == 3)
				format = GL_RGB;
			else if (nrComponents == 4)
				format = GL_RGBA;

			glBindTexture(GL_TEXTURE_2D, textureID);
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			stbi_image_free(data);
		}
		else
		{
			PH_LOG_ERROR("Texture failed to load at path: %s", filename.c_str());
		}

		return textureID;
	}
}



