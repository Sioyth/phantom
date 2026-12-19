# PhantomEngine: the runtime library. It knows nothing about the editor, so
# the same library can later power a standalone game runtime.

file(GLOB_RECURSE PHANTOM_ENGINE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h)

add_library(PhantomEngine STATIC ${PHANTOM_ENGINE_SOURCES})
add_library(Phantom::Engine ALIAS PhantomEngine)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src FILES ${PHANTOM_ENGINE_SOURCES})

# Headers are included as "Phantom/Renderer/Shader.h" etc.
target_include_directories(PhantomEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

find_package(OpenGL REQUIRED)

target_link_libraries(PhantomEngine
    PUBLIC
        Phantom::glad
        Phantom::glm
        Phantom::EnTT
        Phantom::imgui
        glfw
        assimp::assimp
        OpenGL::GL
    PRIVATE
        Phantom::stb)

# Engine assets (built-in shaders) are copied next to the executables at build
# time; PHANTOM_ENGINE_ASSETS is the folder name they are looked up in.
target_compile_definitions(PhantomEngine PUBLIC
    GLFW_INCLUDE_NONE
    PHANTOM_ENGINE_ASSETS="engine-assets")

set(PHANTOM_ENGINE_ASSETS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets
    CACHE INTERNAL "Location of the engine's built-in assets")

phantom_set_compiler_options(PhantomEngine)
set_target_properties(PhantomEngine PROPERTIES FOLDER Phantom)

# Call this from any executable that links the engine, so its built-in assets
# are available next to the binary.
function(phantom_copy_engine_assets target)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${PHANTOM_ENGINE_ASSETS_DIR}
            $<TARGET_FILE_DIR:${target}>/engine-assets
        COMMENT "Copying engine assets for ${target}")
endfunction()
