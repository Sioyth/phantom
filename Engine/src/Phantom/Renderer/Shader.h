#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

#include <glm/glm.hpp>

namespace Phantom
{
	// An OpenGL shader program. Owns the GL handle: move-only.
	class Shader
	{
		public:
			Shader() = default; // Empty program: call Compile() with in-memory sources.
			Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
			~Shader();

			Shader(const Shader&) = delete;
			Shader& operator=(const Shader&) = delete;
			Shader(Shader&& other) noexcept;
			Shader& operator=(Shader&& other) noexcept;

			static std::optional<std::string> ReadFile(const std::filesystem::path& path);

			// Recompiles from source. On failure the previous program is kept.
			bool Compile(std::string_view vertexSource, std::string_view fragmentSource);
			bool Reload();

			void Bind() const;
			static void Unbind();

			unsigned int ID() const { return _id; }
			bool IsValid() const { return _id != 0; }

			void SetInt(const std::string& name, int value);
			void SetFloat(const std::string& name, float value);
			void SetFloat3(const std::string& name, const glm::vec3& value);
			void SetFloat4(const std::string& name, const glm::vec4& value);
			void SetMat4(const std::string& name, const glm::mat4& value);

		private:
			int UniformLocation(const std::string& name);
			void Release();

			unsigned int _id = 0;
			std::filesystem::path _vertexPath;
			std::filesystem::path _fragmentPath;
			std::unordered_map<std::string, int> _uniformLocations;
	};
}
