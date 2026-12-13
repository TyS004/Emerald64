# Emerald 64

A small C++17 game engine with a built-in scene editor and a desktop runtime, plus an experimental backend that targets the **Nintendo 64**.

Scenes are authored once in the editor and saved as plain JSON. The same scene can then be played in the desktop runtime or loaded by the N64 runtime.

<p align="center">
  <img src="screenshots/Editor.png" alt="Emerald 64 Editor" width="820"><br>
  <em>The editor: scene hierarchy, live viewport, inspector and asset list.</em>
</p>

<p align="center">
  <img src="screenshots/Runtime.png" alt="Emerald 64 Runtime" width="520"><br>
  <em>The desktop runtime playing the same scene.</em>
</p>

## Features

**Engine**
- Entity-component-system with a component registry and per-component JSON serialization
- Built-in components: `Transform`, `Mesh`, `Camera`, `PointLight`, `Rigidbody`
- Layer stack (`SceneLayer`, `PhysicsLayer`, plus editor/runtime layers) driven by a single engine loop
- Handle-based asset manager for meshes and textures
- Scene save/load to JSON
- Backend-agnostic `IRenderer`, `Window` and `Input` interfaces, so platforms plug in underneath the engine

**Editor**
- Dockable ImGui interface: **Scene** list, **Viewport**, **Inspector** and **AssetManager** panels
- Viewport overlay showing FPS, frame time, VSync state and draw-call count
- Selection outline (stencil-based) and billboarded camera icons in the viewport
- Edit transforms, mesh/texture assignment and point lights from the inspector
- Drag-and-drop model import: drop a model file onto the window and it is converted with [Assimp](https://github.com/assimp/assimp) into the engine's `.e64mesh` format
- Save/load scenes from the **File** menu

**Rendering**
- [SDL3 GPU](https://wiki.libsdl.org/SDL3/CategoryGPU) backend: DXIL shaders on Windows, MSL shaders on macOS
- Textured, lit meshes with point lights
- Stencil-outline and post-processing passes
- Shaders written in HLSL (compiled with DXC on Windows) with Metal counterparts

**Nintendo 64 (experimental)**
- Renderer built on [libdragon](https://github.com/DragonMinded/libdragon) and [tiny3d](https://github.com/HailToDodongo/tiny3d)
- Loads `scenes/scene.json` from the ROM filesystem and renders meshes with fixed-point transforms
- Analog stick moves the camera, C-stick looks around, optional on-screen debug text

## Project layout

```
engine/    Core library (builds as the E64 shared library): ECS, assets, layers, serialization, interfaces
editor/    Editor executable (ImGui UI, camera, asset importer, input)
runtime/   Runtime executables: SDL/ (desktop) and N64/
platform/  Platform backends: SDL/ (window, input, GPU renderer) and N64/
assets/    Shaders, scenes, meshes, textures, fonts
vendor/    Third-party dependencies (git submodules)
screenshots/
```

## Building

### Requirements
- CMake 3.15+
- A C++17 compiler (MSVC on Windows, Clang on macOS)
- Ninja (recommended; used by the included `CMakeSettings.json`)
- **Windows only:** the DirectX Shader Compiler (`dxc`) on your `PATH`, e.g. from the Windows SDK or the Vulkan SDK. Shaders are compiled to `.dxil` as part of the build.

### Steps

Clone with submodules (SDL3, GLM, Dear ImGui docking fork, Assimp, libdragon, tiny3d):

```sh
git clone --recursive https://github.com/TyS004/Emerald64.git
cd Emerald64
git checkout Win32Fix   # Windows fixes
```

Already cloned without `--recursive`?

```sh
git submodule update --init --recursive
```

Configure and build:

```sh
cmake -S . -B out/build/x64-Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build out/build/x64-Debug
```

This produces three targets: `E64` (the engine library), `E64Editor` and `E64Runtime`.

> **Working directory matters.** The executables locate `assets/` relatively (`../../../assets/` on Windows, `../assets/` on macOS). Run them from the build output folder: `out/build/x64-Debug` on Windows, or a build folder one level below the repo root on macOS (e.g. `build/`).

Visual Studio users can also open the folder directly; `CMakeSettings.json` already defines an `x64-Debug` configuration.

## Running

```sh
cd out/build/x64-Debug
./E64Editor
./E64Runtime
```

## Controls

### Editor

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move the editor camera |
| `Z` | Toggle mouse capture (mouse look) |
| `V` | Toggle VSync |
| `F1` | Toggle debug mode |
| `F10` | Launch the runtime |
| `Backspace` | Delete the selected entity |
| `Ctrl + S` | Save scene |
| `Esc` | Quit |

Drop a model file (FBX, OBJ and other Assimp-supported formats) onto the editor window to import it.

### Runtime

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move the scene camera |

## Scene format

Scenes live in `assets/scenes/` as JSON. Each entity lists its components:

```json
{
  "entities": [
    {
      "id": 0,
      "Transform": { "position": [10.0, -2.0, -7.0], "rotation": [0, 0, 0], "scale": [1, 1, 1] },
      "Mesh": { "mesh_path": ["default"], "texture_path": ["default"] },
      "PointLight": { "color": [0.78, 0.10, 0.10, 1.0], "intensity": 7.5 }
    }
  ]
}
```

## Architecture notes

- `Engine::run()` polls input, then calls `OnUpdate`, `OnRender` and `OnImGuiRender` on every attached layer, then submits the frame.
- Everything platform-specific sits behind `IRenderer`, `Window` and `Input`. The SDL3 GPU and N64 backends are separate implementations of the same interfaces.
- The shared `EngineCtx` holds the active window, renderer, input, scene and asset manager, and the current mode (`EDITOR`, `DESKTOP_RUNTIME`, `N64_RUNTIME`).

## Status

Emerald 64 is a work in progress. The editor and desktop runtime are the most complete parts. The N64 backend has source in `runtime/N64` and `platform/N64` but no build configuration in this repository yet.

## Third-party libraries

[SDL3](https://github.com/libsdl-org/SDL) · [GLM](https://github.com/g-truc/glm) · [Dear ImGui](https://github.com/ocornut/imgui) (docking branch) · [Assimp](https://github.com/assimp/assimp) · [nlohmann/json](https://github.com/nlohmann/json) · [stb_image](https://github.com/nothings/stb) · [libdragon](https://github.com/DragonMinded/libdragon) · [tiny3d](https://github.com/HailToDodongo/tiny3d)