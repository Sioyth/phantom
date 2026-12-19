cmake_minimum_required(VERSION 3.24)

project(Phantom
    VERSION 0.1.0
    DESCRIPTION "Phantom game engine and editor"
    LANGUAGES C CXX)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Put every executable and shared library in one folder so the editor finds
# its runtime DLLs on Windows without any copying.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(PHANTOM_BUILD_EDITOR "Build the Phantom editor application" ON)
option(PHANTOM_WARNINGS_AS_ERRORS "Treat compiler warnings as errors in Phantom targets" OFF)
option(PHANTOM_ENABLE_SANITIZERS "Build Phantom targets with AddressSanitizer + UBSan (GCC/Clang)" OFF)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(PhantomCompilerOptions)

# ---------------------------------------------------------------------------
# Targets
# ---------------------------------------------------------------------------
add_subdirectory(ThirdParty)
add_subdirectory(Engine)

if(PHANTOM_BUILD_EDITOR)
    add_subdirectory(Editor)
    if(MSVC)
        set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT PhantomEditor)
    endif()
endif()
