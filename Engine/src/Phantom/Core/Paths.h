#pragma once

#include <filesystem>
#include <string_view>

namespace Phantom
{
	// Resolves files shipped with the engine (built-in shaders etc.) no
	// matter which working directory the executable was started from.
	class Paths
	{
		public:
			static void Init(const char* argv0);
			static std::filesystem::path ExecutableDirectory() { return _executableDir; }
			static std::filesystem::path EngineAsset(std::string_view relativePath);

		private:
			static inline std::filesystem::path _executableDir;
	};
}
