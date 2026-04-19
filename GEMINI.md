# SagardoEngine Project Context

SagardoEngine is a custom-built, multi-language game engine featuring a high-performance C++ core and a modern C# editor.

## Project Overview

- **Core Engine (C++):** A modular engine using OpenGL 4.3+ for rendering, Flecs for ECS, and GLFW/GLAD for platform abstraction.
- **Editor (C#):** A cross-platform editor built with .NET 10.0 and Avalonia UI, using MVVM pattern.
- **Interoperability:** The editor hosts the engine's output by sharing GPU textures via `LinuxDmaBuf` (on Linux).

## Technologies

- **C++ Core:** C++26 standard.
  - **Rendering:** OpenGL 4.3 Core Profile.
  - **ECS:** [Flecs](https://github.com/SanderMertens/flecs).
  - **Math:** [GLM](https://github.com/g-truc/glm).
  - **Windowing/Context:** [GLFW](https://www.glfw.org/), [GLAD](https://glad.dav1d.de/).
  - **Asset Loading:** [Assimp](https://github.com/assimp/assimp) (Models), [stb_image](https://github.com/nothings/stb) (Textures).
- **C# Editor:** .NET 10.0.
  - **UI Framework:** [Avalonia UI](https://avaloniaui.net/).
  - **Mvvm Tooling:** CommunityToolkit.Mvvm.

## Building and Running

### C++ Engine & Main Application
The C++ part is managed by CMake.
```bash
# Configure and build
cmake -B build
cmake --build build

# Run the main demo application
./build/SagardoEngine.Main
```
*Note: The root `main.cpp` serves as the primary entry point for testing engine features.*

### C# Editor
Requires the .NET 10 SDK.
```bash
dotnet run --project src/Editor/SagardoEngine.Editor/SagardoEngine.Editor.csproj
```

### Running Tests
```bash
ctest --test-dir build
```
*Note: Currently, `SagardoEngine.Tests` may have configuration issues in its main.cpp.*

## Development Conventions

### Engine Architecture (ECS)
- **Systems:** Implement logic by inheriting from `SagardoEngine::Ecs::ISystem` and overriding `Run(flecs::world& world, float deltaTime)`.
- **Components:** Simple POD structs located in `SagardoEngine/Components.h`.
- **GameObjects:** A wrapper around Flecs entities, providing a familiar `AddComponent<T>` API.
- **Lifecycle:** Systems are typically instantiated and manually invoked within `Scene::Start`, `Scene::Update`, and `Scene::Stop`.

### Project Structure
- `src/Engine`: Core library implementation and headers.
- `src/Editor`: Avalonia-based editor source code.
- `src/Player`: Standalone engine runtime.
- `src/res`: Default asset directory (copied to the build directory post-build).
- `external`: Third-party library source/headers (GLAD, stb).

### Coding Style
- **C++:** Uses modern features (C++26). Prefers `std::print`/`std::println` over `printf` or `cout`.
- **Naming:** PascalCase for Classes/Methods, camelCase or `_camelCase` for private fields.
- **Resource Management:** Prefer `std::filesystem::path` for file operations.

## Key Files
- `CMakeLists.txt`: Root build configuration.
- `src/main.cpp`: Main engine demonstration and entry point.
- `src/Engine/include/SagardoEngine/Components.h`: Central component definitions.
- `src/Engine/src/Scene.cpp`: Where systems and GameObjects are managed.
- `src/Editor/SagardoEngine.Editor/Controls/EngineCompositionHandler.cs`: Integration point between C++ and C#.
