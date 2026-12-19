#include "Shader.h"

#include <fstream>
#include <sstream>
#include <utility>

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include "Phantom/Core/Base.h"

namespace Phantom
{
	namespace
	{
		unsigned int CompileStage(GLenum stage, std::string_view source)
		{
			const unsigned int shader = glCreateShader(stage);
			const char* src = source.data();
			const GLint length = static_cast<GLint>(source.size());
			glShaderSource(shader, 1, &src, &length);
			glCompileShader(shader);

			GLint success = 0;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success)
			{
				GLint logLength = 0;
				glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
				std::string log(static_cast<std::size_t>(logLength > 0 ? logLength : 1), '\0');
				glGetShaderInfoLog(shader, logLength, nullptr, log.data());
				PH_LOG_ERROR("%s shader compilation failed:\n%s",
					stage == GL_VERTEX_SHADER ? "Vertex" : "Fragment", log.c_str());
				glDeleteShader(shader);
				return 0;
			}
			return shader;
		}
	}

	Shader::Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath)
		: _vertexPath(vertexPath), _fragmentPath(fragmentPath)
	{
		Reload();
	}

	Shader::~Shader()
	{
		Release();
	}

	Shader::Shader(Shader&& other) noexcept
		: _id(std::exchange(other._id, 0)),
		  _vertexPath(std::move(other._vertexPath)),
		  _fragmentPath(std::move(other._fragmentPath)),
		  _uniformLocations(std::move(other._uniformLocations))
	{
	}

	Shader& Shader::operator=(Shader&& other) noexcept
	{
		if (this != &other)
		{
			Release();
			_id = std::exchange(other._id, 0);
			_vertexPath = std::move(other._vertexPath);
			_fragmentPath = std::move(other._fragmentPath);
			_uniformLocations = std::move(other._uniformLocations);
		}
		return *this;
	}

	void Shader::Release()
	{
		if (_id != 0)
			glDeleteProgram(_id);
		_id = 0;
	}

	std::optional<std::string> Shader::ReadFile(const std::filesystem::path& path)
	{
		std::ifstream file(path, std::ios::in | std::ios::binary);
		if (!file)
		{
			PH_LOG_ERROR("Could not open shader file '%s'", path.string().c_str());
			return std::nullopt;
		}
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	bool Shader::Reload()
	{
		if (_vertexPath.empty() || _fragmentPath.empty())
			return false;
		const auto vertex = ReadFile(_vertexPath);
		const auto fragment = ReadFile(_fragmentPath);
		if (!vertex || !fragment)
			return false;
		return Compile(*vertex, *fragment);
	}

	bool Shader::Compile(std::string_view vertexSource, std::string_view fragmentSource)
	{
		const unsigned int vertex = CompileStage(GL_VERTEX_SHADER, vertexSource);
		const unsigned int fragment = CompileStage(GL_FRAGMENT_SHADER, fragmentSource);
		if (vertex == 0 || fragment == 0)
		{
			glDeleteShader(vertex);
			glDeleteShader(fragment);
			return false;
		}

		const unsigned int program = glCreateProgram();
		glAttachShader(program, vertex);
		glAttachShader(program, fragment);
		glLinkProgram(program);

		// The program keeps the compiled stages; the shader objects can go.
		glDetachShader(program, vertex);
		glDetachShader(program, fragment);
		glDeleteShader(vertex);
		glDeleteShader(fragment);

		GLint success = 0;
		glGetProgramiv(program, GL_LINK_STATUS, &success);
		if (!success)
		{
			GLint logLength = 0;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
			std::string log(static_cast<std::size_t>(logLength > 0 ? logLength : 1), '\0');
			glGetProgramInfoLog(program, logLength, nullptr, log.data());
			PH_LOG_ERROR("Shader program link failed:\n%s", log.c_str());
			glDeleteProgram(program);
			return false;
		}

		Release();
		_id = program;
		_uniformLocations.clear();
		return true;
	}

	void Shader::Bind() const
	{
		glUseProgram(_id);
	}

	void Shader::Unbind()
	{
		glUseProgram(0);
	}

	int Shader::UniformLocation(const std::string& name)
	{
		if (auto it = _uniformLocations.find(name); it != _uniformLocations.end())
			return it->second;

		const int location = glGetUniformLocation(_id, name.c_str());
		_uniformLocations.emplace(name, location);
		return location;
	}

	void Shader::SetInt(const std::string& name, int value)
	{
		glUniform1i(UniformLocation(name), value);
	}

	void Shader::SetFloat(const std::string& name, float value)
	{
		glUniform1f(UniformLocation(name), value);
	}

	void Shader::SetFloat3(const std::string& name, const glm::vec3& value)
	{
		glUniform3fv(UniformLocation(name), 1, glm::value_ptr(value));
	}

	void Shader::SetFloat4(const std::string& name, const glm::vec4& value)
	{
		glUniform4fv(UniformLocation(name), 1, glm::value_ptr(value));
	}

	void Shader::SetMat4(const std::string& name, const glm::mat4& value)
	{
		glUniformMatrix4fv(UniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
	}
}
