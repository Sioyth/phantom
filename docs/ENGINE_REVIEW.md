# Phantom engine review

This document records what changed in the CMake/Engine–Editor restructure, the
bugs that were fixed along the way, and a prioritised list of improvements to
bring the codebase closer to how production (AAA) engines are organised. It's
written to be a learning guide as much as a to-do list.

## 1. What changed

### Build system
* **Visual Studio project → CMake.** `Phantom.sln`/`Core.vcxproj` are replaced by
  `CMakeLists.txt` + `CMakePresets.json`. Visual Studio, CLion, VS Code and
  plain Ninja all work from the same description, on Windows, Linux and macOS.
* **Targets with real dependencies.** `PhantomEngine` (static lib) and
  `PhantomEditor` (exe) link to namespaced targets (`Phantom::glad`,
  `Phantom::imgui`, `assimp::assimp`, `glfw`…). Include paths and defines flow
  through `target_link_libraries`, so nothing is configured by hand.
* **No binaries in git.** The Windows-only `glfw3.lib` and the Assimp headers
  (whose `.lib` was never committed, so a fresh clone could not link) are
  gone. GLFW 3.4 and Assimp 5.4.3 are fetched at a pinned version. Assimp is
  built with only the OBJ, FBX and glTF importers to keep build times low.
* **Warnings and sanitizers.** Phantom code builds with `/W4` or
  `-Wall -Wextra -Wpedantic` (third-party code is excluded) and currently has
  zero warnings on GCC 13. `PHANTOM_WARNINGS_AS_ERRORS` and an `ninja-asan` preset
  (AddressSanitizer + UBSan) are available.
* **CI.** `.github/workflows/build.yml` builds on Ubuntu and Windows for every
  push and PR.

### Architecture: Engine library, Editor application
Before, everything lived in one executable and `Application` directly called
`EditorLayer::Instance()->Update()`. The engine could not exist without the
editor. Now:

* `Phantom::Application` owns the window, the ImGui context, a `LayerStack`
  and the main loop. Its constructor no longer runs the loop (that made the
  object unusable after construction and `main` leaked it).
* Clients implement `Phantom::CreateApplication()`; the engine provides
  `main()` in `EntryPoint.h`. The editor is `EditorApplication`, which pushes
  an `EditorLayer`.
* `Layer` has `OnAttach / OnDetach / OnUpdate / OnImGuiRender`. Layers are
  detached in reverse order **before** the GL context is destroyed, so GPU
  resources are released while it is still valid.
* The renderer takes a `RenderView` (view, projection, position) instead of an
  `EditorCamera`, so the engine has no editor dependency. A game camera
  (`Camera` component) can fill the same struct.
* The shader graph, panels, and editor camera moved to `Editor/` under the
  `Phantom::Editor` namespace.
* Panels are objects owned by `EditorLayer` instead of classes with static
  state. That removed the global `FrameBuffer` whose destructor ran after
  the GL context was gone.

### Bugs fixed
| Where | Problem | Fix |
| --- | --- | --- |
| `Window::~Window` | `delete` on a `GLFWwindow*` (GLFW owns that memory) | `glfwDestroyWindow` |
| `Transform::up/right/forward`, `EditorCamera::Proj`, `Input::GetMousePos` | Returned `const&` to a temporary (dangling reference, UB) | Return by value |
| `FrameBuffer` | No depth attachment, so depth testing in the viewport did nothing | Added a `DEPTH24_STENCIL8` renderbuffer |
| `FrameBuffer::Bind` | Viewport stayed at the window size while rendering into a differently sized target | `Bind()` sets the viewport |
| `Shader::Load` | `return nullptr;` into a `std::string` (throws/crashes when a file is missing) | `std::optional<std::string>` + logged error |
| Shader paths | `"src/shader/default.vert"` only worked from one working directory, with Windows' case-insensitive paths | Assets copied next to the exe, resolved by `Paths::EngineAsset` |
| Includes | `../shader/…`, `../components/…` vs folders `Shader/`, `Components/`, plus `<glfw/glfw3.h>` | Consistent paths; builds on case-sensitive file systems |
| `Mesh::Render` | Sampler uniforms set with `glUniform1f` (sampler uniforms must be ints) | `Shader::SetInt` |
| `Model` | Directory split on `'\\'` only | `std::filesystem::path` |
| `Light` | `Light() = default` + a constructor with all-default arguments made default construction ambiguous | One constructor |
| `Scene::~Scene` | Deleted an uninitialised `_activeCamera` pointer | Removed; entities are owned by `unique_ptr` |
| `Entity` | Cached a `Transform*` into an EnTT pool (dangles when the pool grows); never destroyed its registry entity | Always fetch from the registry; destroy on destruction |
| `SceneManager::ChangeScene` | `operator[]` silently inserted a null scene for an unknown name | `find`; returns `false` |
| `Time` | Delta time accumulated in a `float` (loses precision after hours) | `double` |
| `default.frag` | Blinn-Phong half vector used `L + cameraPos` instead of `L + V` | Fixed (the shader still outputs flat colour, as before) |
| Light uniforms | `_light.*` and `cameraPos` were never uploaded | Renderer sets them from the first `Light` in the scene |
| `SceneHierarchy` | Recursed into `child->Children()[j]` instead of `child`; used the name as both format string and ImGui ID | Fixed recursion, `%s`, pointer IDs, and refuse parenting to a descendant |
| `UniformValue::GetDataAddress` | Returned the address of the `shared_ptr` itself, so reads and ImGui edits wrote into the smart pointer's bytes | Returns the value; storage allocated per `DataType` |
| `NodeVariable` (Time) | Owning `shared_ptr` around a static `double` (deleted a static at exit) | Non-owning alias |
| `OutputNode` | Only wrote `shadergraph.frag` if it already existed, so the first compile used an empty file | Compiles from memory; file kept for inspection |
| Shader graph | Function-static `windowSize` shared by every node; `!flags & NoGrid` precedence bug; leaked nodes and slot data; deleting a node left dangling links | Per-node size, fixed precedence, ownership + cleanup |

The editor was run under Xvfb + Mesa llvmpipe (OpenGL 4.6) with ASan/UBSan
enabled: it renders the default scene and shuts down with no sanitizer errors
and no leaks.

## 2. Recommended next steps (in priority order)

1. **GPU resource ownership.** `Mesh` copies share VAO/VBO handles and never
   free them. Introduce move-only `VertexArray`, `VertexBuffer`, `IndexBuffer`,
   `Texture2D` classes (like `Shader` and `FrameBuffer` now are) and have meshes
   and models hold `std::shared_ptr` to them through an asset manager.
2. **Asset system.** Load models, textures and shaders through an
   `AssetManager` keyed by a UUID/handle, with caching and hot reload. This
   replaces `Shader::_defaultShader`-style statics and the raw paths in `Model`.
3. **Render abstraction.** Put a thin `RenderCommand`/`RendererAPI` layer
   between the renderer and OpenGL so a Vulkan/D3D12 backend is possible later,
   then move to a render queue: collect draw items, sort by shader/material,
   submit. Uniform buffers for per-frame data (camera, lights) instead of
   per-draw `glUniform` calls.
4. **Events.** Window/input events (resize, key, mouse, close) dispatched
   through the layer stack top-down, so the editor can block game input when
   ImGui wants the keyboard. Replace raw GLFW key codes with engine `KeyCode`s.
5. **Scene graph in ECS.** Store parent/children as a `Relationship`
   component (entity handles, not raw `Entity*`), compute world transforms in a
   system, and make `Entity` a lightweight `(entt::entity, Scene*)` handle
   that can be copied freely.
6. **Transform.** Store position / rotation (quaternion) / scale and build the
   matrix on demand. The current incremental `glm::translate(_matrix, ...)`
   makes translations depend on the current rotation and scale.
7. **Serialization.** Save and load scenes (YAML or JSON) so the editor can
   edit persistent content; this unlocks play-in-editor (copy scene, run,
   restore).
8. **Logging and profiling.** Swap the `PH_LOG_*` macros for spdlog, and add
   Tracy (or Optick) zones around the frame, renderer and ImGui.
9. **Editor features.** Inspector panel for the selected entity, gizmos
   (ImGuizmo), content browser, play/stop toolbar.
10. **Shader graph.** Generate GLSL from the node graph (today it bakes a
    constant colour), give nodes typed ports, and store nodes with
    `unique_ptr` instead of raw `new`/`delete`.
11. **Tests.** Add a `Tests/` target (doctest or Catch2) for math, ECS and
    serialization; CI already builds on two platforms.
12. **Runtime target.** Add a `PhantomRuntime` (or `Sandbox`) executable that
    links the engine without the editor, to keep the boundary honest.
13. **Code style.** Add `.clang-format`/`.clang-tidy` and apply them in one
    dedicated commit. The code currently mixes `_camelCase` members with
    PascalCase/lowerCase methods; pick one convention.
