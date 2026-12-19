# Third-party dependencies.
#
# Small, source-only libraries are vendored in this folder and wrapped in
# CMake targets. Larger libraries that need their own build (GLFW, Assimp)
# are fetched at configure time at a pinned version, so the repository no
# longer carries prebuilt Windows-only binaries.

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# Keep third-party code out of Phantom's warning flags and IDE folders.
set(CMAKE_FOLDER ThirdParty)

# --- GLFW ------------------------------------------------------------------
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
    GIT_SHALLOW    TRUE)

# --- Assimp ----------------------------------------------------------------
# Only the importers Phantom actually uses are enabled, which cuts build time
# from minutes to seconds. Add more formats here when the engine needs them.
set(ASSIMP_BUILD_TESTS            OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL                OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS     OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES          OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS     OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT              ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB             ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER     ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER     ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER    ON  CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS             OFF CACHE BOOL "" FORCE)

FetchContent_Declare(assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG        v5.4.3
    GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(glfw assimp)

# --- glad (OpenGL 4.6 core loader) -------------------------------------------
add_library(glad STATIC glad/src/glad.c)
target_include_directories(glad SYSTEM PUBLIC glad/include)
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})

# --- GLM (header only) -------------------------------------------------------
add_library(glm INTERFACE)
target_include_directories(glm SYSTEM INTERFACE glm/include)
target_compile_definitions(glm INTERFACE GLM_FORCE_SILENT_WARNINGS)

# --- EnTT (header only) ------------------------------------------------------
add_library(EnTT INTERFACE)
target_include_directories(EnTT SYSTEM INTERFACE entt/include)

# --- stb_image (header only; implementation lives in the engine) -------------
add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE stb/include)

# --- Dear ImGui (docking branch, with GLFW + OpenGL3 backends) ---------------
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/imgui/include/imgui)
add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp)
# Both <imgui/imgui.h> and the backends' own "imgui.h" includes must resolve.
target_include_directories(imgui SYSTEM PUBLIC imgui/include ${IMGUI_DIR})
target_link_libraries(imgui PUBLIC glfw)

# --- Aliases: consumers link to namespaced names ------------------------------
add_library(Phantom::glad  ALIAS glad)
add_library(Phantom::glm   ALIAS glm)
add_library(Phantom::EnTT  ALIAS EnTT)
add_library(Phantom::stb   ALIAS stb)
add_library(Phantom::imgui ALIAS imgui)
