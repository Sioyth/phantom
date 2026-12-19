#pragma once

#include <cstdio>
#include <cstdlib>
#include <memory>

// ---------------------------------------------------------------------------
// Logging
// Minimal printf-style logging. Swap the implementation for spdlog (or your
// own sink system) later without touching call sites.
// ---------------------------------------------------------------------------
#define PH_LOG_INFO(...)  do { std::fprintf(stdout, "[Phantom] ");        std::fprintf(stdout, __VA_ARGS__); std::fputc('\n', stdout); } while (0)
#define PH_LOG_WARN(...)  do { std::fprintf(stderr, "[Phantom][warn] ");  std::fprintf(stderr, __VA_ARGS__); std::fputc('\n', stderr); } while (0)
#define PH_LOG_ERROR(...) do { std::fprintf(stderr, "[Phantom][error] "); std::fprintf(stderr, __VA_ARGS__); std::fputc('\n', stderr); } while (0)

// ---------------------------------------------------------------------------
// Assertions: active in Debug builds, compiled out in Release.
// ---------------------------------------------------------------------------
#ifdef PH_DEBUG
    #define PH_ASSERT(cond, ...)                                                         \
        do {                                                                             \
            if (!(cond)) {                                                               \
                PH_LOG_ERROR("Assertion failed: %s (%s:%d)", #cond, __FILE__, __LINE__); \
                std::abort();                                                            \
            }                                                                            \
        } while (0)
#else
    #define PH_ASSERT(cond, ...) ((void)0)
#endif

namespace Phantom
{
	template<typename T>
	using Scope = std::unique_ptr<T>;

	template<typename T>
	using Ref = std::shared_ptr<T>;
}
