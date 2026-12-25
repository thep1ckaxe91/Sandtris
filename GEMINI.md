# Sandtris: Refactor for Correctness and Performance - Technical Guide

## 1. Project Objective

Refactor Sandtris so the sand simulation is correct first (TDD against the library underneath the executable) and fast second (higher resolution, many more particles). The project targets C++23 with Conan 2 and CMake.

## 2. Architecture & Layout

### 2.1. External Engine: `libsdlgame/0.1.0`
The former in-repo engine is now a separate Conan package.
*   **CMake target:** `libsdlgame::libsdlgame`; headers are included as `<sdlgame/...>`.
*   **Wraps:** SDL2, SDL2_image, SDL2_ttf, SDL2_mixer with a Pygame-inspired API.
*   **Optimization flags** (`-O3 -ftree-vectorize -march=native`) live in the package's own build, not in this repo.

### 2.2. Unified `src/` Layout
Headers and sources are co-located; there is no separate headers directory. All local includes are `src/`-rooted (e.g. `#include "game/sim/Sand.hpp"`).

*   `src/main.cpp`: thin entry point (the `Sandtris` executable).
*   `src/framework/`: reusable loop, scene, transition, widget, animation and invariant-type code (`Game`, `Scene`, `SceneTransition`, `scene_transitions`, `Button`, `Slider`, `Animation`, `SplashScreen`, `Types.hpp`).
    *   **Directory split only, not yet a separate library:** `Game.hpp` still includes `game/app/{Assets,AudioManager,SaveData}.hpp` and `Button.cpp` includes `game/app/TetrisEvent.hpp`. These must be cut before `framework/` can build on its own.
*   `src/game/sim/`: simulation core (`Grid`, `Sand`, `SimConfig`, `Tetrimino`, `TetriminoController`, `tetriminoes`). `Sand`, `SimConfig`, `Tetrimino`, `tetriminoes` are already SDL-free; `Grid` and `TetriminoController` still depend on `Game&`.
*   `src/game/app/`: application wiring, assets, audio, persistence, render/event config (`Sandtris`, `Assets`, `Images`, `SFX`, `AudioManager`, `SaveData`, `RenderConfig`, `TetrisEvent`).
*   `src/game/scenes/`: concrete scenes (`GamePlay`, `GameOver`, `MainMenu`, `Option`, `Pause`, `PersonalBest`, `HowToPlay`, `Credit`, `splash_screens`).
*   `src/game/ui/`: legacy button and option widget subclasses (scheduled for collapse in Phase D of `TODO.md`).
*   `tests/`: GoogleTest suite (`my_tests`), discovered by `ctest` through `gtest_discover_tests`.

### 2.3. CMake Targets
*   `sandtris_core`: STATIC library of every `src/**/*.cpp` except `src/main.cpp` (globbed with `CONFIGURE_DEPENDS`). `PUBLIC` include root is `src/`, `PUBLIC` link is `libsdlgame::libsdlgame`, warnings are `-Wall -Wextra -Wshadow -Wpedantic`.
*   `Sandtris`: executable from `src/main.cpp`, links `sandtris_core`, copies `assets/` next to the binary after build.
*   `my_tests`: GTest executable (`tests/CMakeLists.txt`), links `sandtris_core`, `GTest::gtest`, `GTest::gtest_main`.
*   **Sanitizers:** `-fsanitize=address,undefined -fno-omit-frame-pointer` are enabled in `Debug` and `RelWithDebInfo`.
*   **Why the library/executable split:** `gtest_main` and `src/main.cpp` cannot both provide `main()`, and the library is compiled once and shared by the game and the tests.

## 3. Build System & Dependency Management

### 3.1. Conan 2
*   **Config:** `conanfile.py` and the repo-local `conan_profile`.
*   **Requires:** `protobuf/6.32.1`, `gtest/1.17.0`, `sdl/2.32.10`, `sdl_ttf/2.24.0`, `sdl_image/2.8.8`, `sdl_mixer/2.8.1`, `libsdlgame/0.1.0`; `tool_requires("m4/1.4.19")`.
*   **Options:** `sdl/*:wayland=False`, `sdl/*:pulse=True`, `pulseaudio/*:shared=True`.
*   **`conan_profile`:** includes `default`, replaces `gettext/*` with `gettext/1.0`, and sets `tools.build:cflags=["-std=gnu17"]`. This works around the gettext 0.26 `_Generic` build failure on glibc 2.44 / GCC 16 that appears when building PulseAudio from source.
*   **Layout:** `cmake_layout` writes to `build/<BuildType>/` and generates `CMakeUserPresets.json` (git-ignored) with `conan-debug`, `conan-relwithdebinfo`, `conan-release`.

### 3.2. CMake & Tooling
*   CMake >= 3.24, C++23, `CMAKE_EXPORT_COMPILE_COMMANDS ON`.
*   `.clangd` sets `CompilationDatabase: build/RelWithDebInfo`; `build/compile_commands.json` is a symlink to `build/RelWithDebInfo/compile_commands.json`.

## 4. Build, Test & Profiling Commands

*   **Via `makefile`:** `make` / `make relwithdebinfo_build` (default), `make debug_build`, `make release_build`, `make hotspot` (perf + hotspot), `make clean`, `make distclean`.
*   **Via Conan + CMake presets** (never pass `--output-folder=build`; never run a bare `cmake -S . -B build` without a preset):
    ```bash
    conan install . --build=missing -s build_type=Debug -pr:a=./conan_profile
    cmake --preset conan-debug
    cmake --build --parallel $(nproc) --preset conan-debug
    ctest --test-dir build/Debug --output-on-failure
    ```
    The same pattern applies to `RelWithDebInfo` (`conan-relwithdebinfo`) and `Release` (`conan-release`).

## 5. Architecture Mandates

*   **SDL:** SDL2 through `libsdlgame` (Conan).
*   **Standard:** C++23.
*   **Memory:** RAII compliance; no raw `new`/`delete` in game logic.
*   **Correctness first:** TDD through `sandtris_core` + GTest comes before low-level performance tuning (SIMD, PMR arenas, concurrency).
*   **Dependency direction:** `src/game/sim/` must end up SDL-free; `src/framework/` must not depend on `src/game/`.
*   **Sanitizers:** keep ASan/UBSan clean in `Debug` and `RelWithDebInfo`.
*   **Roadmap:** see `TODO.md` (Phases B-E first, then the legacy performance phases).

## Coding Ownership Mode
- **Mode:** `Mode 3` (`20% Pareto Handcode + 100% Quiz-Gated Non-Core`)
- **learning_goal:** High-performance sand particle simulation/physics, rendering hot paths, and C++23 SIMD/memory optimization in `src/` (simulation core, framework decoupling, and rendering hot paths).
- **Policy:** `0%` agent edits on `learning_goal` (Socratic review/test execution only). Non-core `80%` (Conan/CMake/GTest/CI scaffolding) is blocked by default and edited ONLY on explicit request after `100%` pass on a 3-question mastery pre-quiz, per `~/.gemini/config/skills/coding-ownership-mode/SKILL.md`.
