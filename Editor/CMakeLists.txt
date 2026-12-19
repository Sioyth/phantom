# PhantomEditor: the editor is just an application built on top of the engine.

file(GLOB_RECURSE PHANTOM_EDITOR_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h)

add_executable(PhantomEditor ${PHANTOM_EDITOR_SOURCES})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src FILES ${PHANTOM_EDITOR_SOURCES})

target_include_directories(PhantomEditor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(PhantomEditor PRIVATE Phantom::Engine)

phantom_set_compiler_options(PhantomEditor)
phantom_copy_engine_assets(PhantomEditor)

set_target_properties(PhantomEditor PROPERTIES
    FOLDER Phantom
    VS_DEBUGGER_WORKING_DIRECTORY $<TARGET_FILE_DIR:PhantomEditor>)
