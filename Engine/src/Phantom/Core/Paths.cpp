#include "Paths.h"

#include <system_error>

namespace Phantom
{
	void Paths::Init(const char* argv0)
	{
		std::error_code ec;
		std::filesystem::path exe = argv0 ? std::filesystem::path(argv0) : std::filesystem::path();
#if defined(__linux__)
		const auto self = std::filesystem::read_symlink("/proc/self/exe", ec);
		if (!ec)
			exe = self;
#endif
		exe = std::filesystem::absolute(exe, ec);
		_executableDir = exe.has_parent_path() ? exe.parent_path() : std::filesystem::current_path(ec);
	}

	std::filesystem::path Paths::EngineAsset(std::string_view relativePath)
	{
		// Next to the executable first (that's where the build copies them),
		// then the working directory as a fallback.
		std::filesystem::path candidate = _executableDir / PHANTOM_ENGINE_ASSETS / relativePath;
		std::error_code ec;
		if (std::filesystem::exists(candidate, ec))
			return candidate;
		return std::filesystem::current_path(ec) / PHANTOM_ENGINE_ASSETS / relativePath;
	}
}
