# Phantom

A small C++20 / OpenGL 4.6 game engine with an ImGui-based editor.

## Layout

```
Phantom/
├── CMakeLists.txt          Root build script
├── CMakePresets.json       Ninja (Debug/Release/ASan) and Visual Studio 2022 presets
├── cmake/                  Shared CMake helpers (warnings, sanitizers)
├── Engine/                 PhantomEngine static library (no editor code)
│   ├── src/Phantom.h       Umbrella header for client applications
│   ├── src/Phantom/Core    Application, Window, Layer/LayerStack, Input, Time, Paths
│   ├── src/Phantom/Renderer Renderer, Shader, Material, Mesh, Model, FrameBuffer
│   ├── src/Phantom/Scene   Scene, Entity, SceneManager, Components
│   ├── src/Phantom/ImGui   ImGui context + theme
│   └── assets/             Built-in engine assets (copied next to every executable)
├── Editor/                 PhantomEditor executable, an Application built on the engine
│   └── src/                EditorLayer, EditorCamera, Panels/, ShaderGraph/
├── ThirdParty/             Vendored glad, glm, EnTT, stb, Dear ImGui (docking)
├── assets/                 Sample content (backpack textures)
└── docs/ENGINE_REVIEW.md   Review of the codebase and roadmap
```

GLFW and Assimp are downloaded at configure time (pinned versions) via CMake
`FetchContent`, so no prebuilt binaries live in the repository.

## How the engine and editor fit together

```
PhantomEditor (exe)                         PhantomEngine (lib)
───────────────────                         ───────────────────
CreateApplication() ──returns──▶ EditorApplication : Application
                                   │  owns Window, ImGui, LayerStack, main loop
                                   └─ PushLayer<EditorLayer>()
                                          OnUpdate:     render scene into viewport FBO
                                          OnImGuiRender: dockspace + panels
```

The engine owns `main()` (`Phantom/Core/EntryPoint.h`) and the frame loop. Any
application (the editor today, a standalone game runtime or test harness later)
implements `Phantom::CreateApplication()` and pushes its own `Layer`s.

## Building

Requirements: CMake 3.24+, a C++20 compiler (MSVC 2022, GCC 11+, Clang 14+), and
an OpenGL 4.6 driver. On Linux also install the X11/Wayland dev packages GLFW
needs (see `.github/workflows/build.yml`).

**Visual Studio 2022**

```
cmake --preset vs2022
```

Then open `build/vs2022/Phantom.sln` (PhantomEditor is the startup project), or
build from the command line with `cmake --build --preset vs2022-debug`.
Visual Studio's "Open Folder" also picks up the presets directly.

**Ninja (any platform)**

```
cmake --preset ninja-debug
cmake --build --preset ninja-debug
./build/ninja-debug/bin/PhantomEditor
```

Other presets: `ninja-release`, and `ninja-asan` (AddressSanitizer + UBSan).

### Options

| Option | Default | |
| --- | --- | --- |
| `PHANTOM_BUILD_EDITOR` | `ON` | Build the editor executable |
| `PHANTOM_WARNINGS_AS_ERRORS` | `OFF` | `-Werror` / `/WX` on Phantom targets |
| `PHANTOM_ENABLE_SANITIZERS` | `OFF` | ASan + UBSan on GCC/Clang |

## Editor controls

Hold the right mouse button over the Scene Viewport, then move with WASD (Q/E
for down/up) and look around with the mouse.
