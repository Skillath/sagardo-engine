# AGENTS.md

SagardoEngine: a C++26 game engine (CMake) plus a C# Avalonia editor (.NET 10). C++ core uses OpenGL 4.3 (Glad2), Flecs ECS, GLFW, Jolt physics, Assimp, stb_image. Linux is the primary dev target (editor↔engine bridges via DMA-BUF).

## Documentation Vault (READ THIS FIRST)

**The canonical architecture documentation lives in an Obsidian vault, NOT in this repo:**

```
/mnt/Data/Workspace/Vaults/SagardoEngine/
├── ARCHITECTURE.md                    # Master index + service dependency graph
├── Core/                              # ECS-Core, RHI-Abstraction, Resource-Management, CSharp-Interop, OOP-Facade
├── Services/                          # One note per major service (13 total)
├── Decisions/Key-Design-Decisions.md  # Rationale for every important decision
└── Migration/Phases.md                # Roadmap (current state + planned phases)
```

The vault is reachable through the **Obsidian MCP tools** (`obsidian_*`): `obsidian_get_workspace_files`, `obsidian_view`, `obsidian_create`, `obsidian_str_replace`, `obsidian_insert`. The project-local `Core/`, `Decisions/`, `Migration/` dirs are empty placeholders — do not confuse them with the vault.

### MANDATORY: keep the vault in sync

- **Every new feature or architectural change MUST be reflected in the vault** — update or create the relevant `Services/`, `Core/`, and `ARCHITECTURE.md` notes before or as part of the work.
- **Every important decision MUST be recorded in `Decisions/Key-Design-Decisions.md`** with: the decision, its rationale (why this option over alternatives), the current reality in code, and a Decision Log entry (date, decision, status). Document decisions as you make them, not retroactively.
- When adding a service, create a `Services/<Name>.md` node linking back to `[[ARCHITECTURE]]` and to its dependencies/dependents.
- Keep the status legend accurate (`✅ Implemented · 🚧 Partial · 🔜 Planned`) — a "Planned" item becomes "Implemented" only when the code actually exists.

Examples of what must be documented: rendering backend selection (runtime, not compile-time), ECS component layout, RHI interfaces, interop C API surface, job system, physics timestep, any new dependency.

## Build

```bash
cmake -B build
cmake --build build --target SagardoEngine.Main   # the working target
./build/SagardoEngine.Main
```

- **A plain `cmake --build build` currently FAILS to link**: `src/Player/main.cpp` and `src/Engine.Tests/main.cpp` define a namespaced `main` (`SagardoEngine::Player::main` / `SagardoEngine::Tests::main`) instead of global `::main`, so those two executables can't link. Either build the `SagardoEngine.Main` target, or configure with `-DBUILD_PLAYER=OFF -DBUILD_TESTING=OFF`. Don't "fix" the namespace without confirming intent.
- First configure needs network: `external/CMakeLists.txt` FetchContent-pulls flecs, glfw, glm, assimp, freetype, JoltPhysics, stb, filewatch, Tracy (zlib fetch is commented out).
- **Binary layout is split**: the exe lands in `build/SagardoEngine.Main`; the static lib and interop shared lib land in `build/bin/debug/` (hardcoded debug dir, even for Release builds). `ARCHIVE_OUTPUT_DIRECTORY_*` settings only relocate static libs, not the executable.
- `./build_and_run` is stale (references `./build/bin/DemoExecutable`); ignore it.
- Warnings are errors-free but strict: `-Wall -Wextra -Wpedantic` (GCC/Clang), `-W4 /permissive-` (MSVC).

## Editor (C#)

```bash
dotnet run --project src/Editor/SagardoEngine.Editor/SagardoEngine.Editor.csproj
```

- Requires .NET 10 SDK + Avalonia 12. **Not part of the CMake build** (it's a `.slnx`, excluded from CMake).
- Build the C++ interop **first**: the csproj copies `libSagardoEngine.Interop.so` from a hardcoded `build/bin/debug/` path (`SagardoEngine.Editor.csproj:13`). The `.so` name + path are Linux-only; the whole editor-embeds-engine flow (DMA-BUF texture share) only works on Linux.

## Tests

`ctest --test-dir build` — but don't rely on it: the `SagardoEngine.Tests` target currently fails to link (same namespaced-`main` bug) and its `main` is a stub that just returns 0. There is no real test framework or assertions; treat it as broken scaffolding, not a verification suite.

## Architecture

- `src/Engine` — static lib `SagardoEngine`. Public API is header-only in `include/SagardoEngine/`. ECS wraps Flecs: `Ecs::World` / `Ecs::Entity` in `include/SagardoEngine/ECS/`; systems implement `Ecs::ISystem::Run(flecs::world&, float deltaTime)`. `Scene` (implements `IStartable`/`IUpdatable`/`IStopable`) owns an `Ecs::World` and `GameObject*`s; components are POD structs in `Components.h`. `GameObject` wraps an `Ecs::Entity` and exposes `AddComponent<T>`/`GetComponent<T>`/`RemoveComponent<T>` (see scene setup in `src/main.cpp`). Links `EGL` publicly (Linux-only).
- `src/Interop` — shared lib `SagardoEngine.Interop`, a C API (`Engine_CreateHosted`, `Engine_Tick`, `Engine_Resize`, `Engine_GetSharedTextureFd`, `Engine_Destroy`) consumed by the editor via P/Invoke (`EngineInterop.cs`). The editor imports the shared texture through `EngineCompositionHandler.cs` (Avalonia `CompositionCustomVisualHandler`, `LinuxDmaBuf`), the C++/C# integration point.
- `src/Player` — standalone runtime (currently broken).
- `src/main.cpp` — the `SagardoEngine.Main` demo/entry point; systems are manually invoked from `Scene::Start/Update/Stop`.
- `src/res` — assets copied beside the exe post-build (`res/` next to `SagardoEngine.Main`).
- `external/glad/` — pre-generated loader; target `glad2` (GL 4.3 by default, `SAGARDO_GL_API` cache var can select 33/43).
- `Core/`, `Decisions/`, `Migration/` are empty, untracked placeholder dirs — the real architecture docs live in the [[#Documentation-Vault]] (`/mnt/Data/Workspace/Vaults/SagardoEngine`).

## Style

C++26: prefer `std::print`/`std::println` over iostream/printf; PascalCase for classes/methods, `camelCase`/`_camelCase` for fields; `std::filesystem::path` for file operations. Designated initializers (`{.X = 0.f}`) are used heavily in scene setup.
