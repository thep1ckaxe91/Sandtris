# Sandtris Refactor TODO List

This document tracks the full architectural and performance refactor of Sandtris.

**Status**: Phase A (config, asset root, strong types, enum split) and the `src/` module reorganization with the `sandtris_core` CMake split are complete.

**Execution Order**: Start at **Phase B** and work top-to-bottom through **Phase E** (enforcing the Function Design & Code Architecture rules) before proceeding to the **Legacy / Subsequent Performance Phases** pushed to the bottom. Doing Phases B–E first eliminates live UB, global state, and god-object coupling so the later PMR/SoA/lock-free work sits on a clean, testable foundation.

---

## Phase B: Core Simulation Purity & Hot-Path Mechanical Sympathy
*Highest performance & correctness ROI. Fixes active physics/OOB bugs and makes the entire simulation deterministically unit-testable in GoogleTest without SDL.*

- [ ] **Decouple `SandSimulation` from `GridRenderer` & `Game&`** ([`src/game/sim/Grid.hpp`](src/game/sim/Grid.hpp), [`src/game/sim/Grid.cpp`](src/game/sim/Grid.cpp), [`src/game/sim/TetriminoController.hpp`](src/game/sim/TetriminoController.hpp), [`src/game/sim/TetriminoController.cpp`](src/game/sim/TetriminoController.cpp), [`src/game/sim/SimConfig.hpp`](src/game/sim/SimConfig.hpp), [`src/game/app/TetrisEvent.hpp`](src/game/app/TetrisEvent.hpp)):
  - Extract pure, SDL-free `SandSimulation` owning SoA `SandField` (`cell_kind` 1B/cell hot physics + `color_noise` 1B/cell render-only), grid-local `ActivePiece` (eliminating repeated `- kGridX` / `- kGridY` conversions), `Tetrimino next`, single `uint64_t score` (remove RNG `score1`/`score2` split), and pre-allocated BFS scratch buffers.
  - Move `SimTickEvents` out of `src/game/app/TetrisEvent.hpp` (it includes `<sdlgame/constants.hpp>`) into an SDL-free header under `src/game/sim/`, and remove screen-space `kGridX`/`kGridY` from `src/game/sim/SimConfig.hpp` once physics uses grid-local coordinates.
  - Extract `GridRenderer` + `TetriminoRenderer` owning `sand_texture`, `ghost`, and piece textures, reading `const SandSimulation&` via `std::span<const uint8_t>` views.
  - Strip all `Game&`, `sdlgame::key::get_pressed()`, `sdlgame::event::post()`, `sdlgame::random::randint()`, `game.m_clock`, `game.m_window_draw_offset`, and `redraw()` calls out of simulation. Inject `PlayerInput`, `dt`, and the RNG at the scene boundary; return `SimTickEvents`.
  - Remove `GamePause` handling from `Grid::handle_event()`; handle pause in the `GamePlay` scene and decode SDL events into `PlayerInput` once (removing duplicate `K_w`/`K_UP` checks and stringly-typed `event["key"]` lookups).
  - Delete the unimplemented `Grid` 4-arg constructor declaration and add `const [[nodiscard]]` to `get_score()`.
- [ ] **Fix `collision_check()` $O(W \cdot H \cdot 16)$ Scan & Dishonest Side Effects** ([`src/game/sim/Grid.cpp`](src/game/sim/Grid.cpp)):
  - Replace the full 14,160-cell × 16-bit `Rect::collidepoint` scan with a pure $O(1)$ `bool collides_at(const SandField&, const ActivePiece&) const noexcept` checking only the 4 precomputed occupied 8×8 blocks.
  - Separate collision detection from depenetration, merging, piece reset, and ghost updates into explicit top-level steps in `SandSimulation::step(...)`.
- [ ] **Fix `step()` Physics Bug & Inlining/RNG Waste** ([`src/game/sim/Grid.cpp`](src/game/sim/Grid.cpp)):
  - Inline cellular-automaton stepping directly into the bottom-up SoA row loop using row pointers (`row_curr`, `row_next`).
  - Fix the `(left == 0, mid == 1, right == 0)` bug where `d_row = 1, d_col = 0` swaps directly into the occupied `mid` cell below (pick diagonal left/right via a fast injected PRNG/parity bit).
  - Early-exit settled sand (`if (left & mid & right) continue;`) *before* rolling RNG or stepping; stop rolling `sdlgame::random::randint(1, max_step_range)` up to 14,080 times/tick on immobile cells.
  - Fix accumulator from `if (update_timer >= fixed_delta_time)` to a bounded fixed-timestep `while` loop.
- [ ] **Eliminate Hot-Path Heap Allocations & Empty-Flood Bug in `check_scoring()`** ([`src/game/sim/Grid.cpp`](src/game/sim/Grid.cpp)):
  - Guard against `CellKind::Empty` / `CellKind::Wall` entering BFS (fixes flooding empty air/wall borders).
  - Seed BFS only from non-empty cells along `col == 1` (gated by a 4-bit color mask on `col == kGridWidth` to skip BFS entirely on ~99% of ticks).
  - Replace per-tick `std::queue<GridPos>` (`std::deque`), per-component `std::vector<GridPos> tmp`, and per-tick stack `std::bitset` zero-fill with pre-allocated flat member scratch buffers + a `uint16_t visited_epoch[]` generation counter ($O(1)$ clear).
  - Clear cells by writing `CellKind::Empty` directly into the SoA kind plane; accept `std::span<const T>` where spans are passed.
- [ ] **Eliminate Redundant Inner Loops & OOB Reads in `normalize_tetrimino()`, `merge()`, `update_ghost()`** ([`src/game/sim/Grid.cpp`](src/game/sim/Grid.cpp)):
  - `normalize_tetrimino`: Replace 16-bit + 2x `Rect::colliderect` loops with a single branchless `std::clamp` using precomputed `min_col`/`max_col`.
  - `merge`: Clamp `[y0, y1)` and `[x0, x1)` once per block outside the inner 8×8 loop, then fill contiguous slices (`std::fill_n`).
  - `update_ghost`: Fix OOB negative-row and unchecked-column reads; recompute only when piece or grid changes instead of column-major cache thrashing every render frame (replace magic `144` with `sandtris::sim::kGridHeight`).
- [ ] **Optimize & Harden `Grid::draw()` Inside `GridRenderer`** ([`src/game/sim/Grid.cpp`](src/game/sim/Grid.cpp)):
  - Wrap `sand_texture.lock()` / `unlock()` in a RAII `TextureLockGuard`.
  - Replace the 14,080 per-frame `color_for(...) + Color{...}` temporaries and the overlapping bit-shift channel bug (`>> 4 & 15`, `>> 2 & 15`, `& 15` on a single byte) with a flat L1-resident `uint32_t kPixelLUT[6][256]` lookup (`pixels[x] = kPixelLUT[kind[x]][noise[x]]`).

---

## Phase C: Resource Ownership, Persistence Boundary & God-Object Teardown
*Eliminates unchecked byte parsing, two-phase init, per-frame disk I/O, and `Game` god-object exposure.*

- [ ] **Rewrite Persistence as a Validated `SaveStore`** ([`src/game/app/SaveData.hpp`](src/game/app/SaveData.hpp), [`src/game/app/SaveData.cpp`](src/game/app/SaveData.cpp)):
  - Replace the unchecked `const char*` helpers (`bytes_to_int`, `bytes_to_double`) with fixed-extent `std::span<const std::byte, sizeof(T)>` + `std::bit_cast` (or the linked `protobuf` dependency).
  - Fix `load_grid_data`: remove the `grid.controller.redraw()` rendering side effect, replace 28,160+ 1-byte `file.read()` calls with a single contiguous buffer read, and validate file length/EOF/enum ranges in a pure `std::expected<GridSnapshot, ParseError> parse_grid_save(std::span<const std::byte>)`.
  - Fix volume persistence: make `get_sfx_volume`/`get_music_volume` strictly read-only (they currently write files when missing), validate via `sandtris::NormalizedVolume` ([`src/framework/Types.hpp`](src/framework/Types.hpp)), replace dead `try/catch` blocks with stream failbit checks + `std::expected`, ensure the save directory exists, and implement the stubs (`get_personal_best`/`set_personal_best`/`save_grid_data`).
  - Fix window persistence: replace unpacked 4-scalar `save_window_info(x, y, w, h)` and the nested `pair<pair<int,int>, pair<int,int>>` magic-zero sentinel with `WindowState = std::variant<Fullscreen, WindowRect>`.
  - Remove the zombie `SaveStore() = default`.
- [ ] **Replace Two-Phase `shared_ptr` Asset Bags with Validated Contiguous Tables** ([`src/game/app/Images.hpp`](src/game/app/Images.hpp), [`src/game/app/Images.cpp`](src/game/app/Images.cpp), [`src/game/app/SFX.hpp`](src/game/app/SFX.hpp), [`src/game/app/SFX.cpp`](src/game/app/SFX.cpp), [`src/game/app/Assets.hpp`](src/game/app/Assets.hpp), [`src/game/app/Assets.cpp`](src/game/app/Assets.cpp)):
  - `Images`: Replace 41 individual `std::shared_ptr<Surface>` members and the copy-paste loader with `std::array<Surface<SDL_TEXTUREACCESS_STATIC>, kImageCount>` indexed by `enum class ImageId : uint8_t` + a `constexpr` path manifest + `static std::expected<Images, LoadError> load(const fs::path& asset_root)` factory (private ctor, returning non-owning `const Surface&` views).
  - `SFX`: Replace 11 public `Sound` fields with `std::array<Sound, kSfxCount>` indexed by `enum class SfxId : uint8_t` + `static std::expected<SFX, LoadError> load(const fs::path& asset_root)` factory.
  - `Images`, `SFX`, `Assets`: remove the two-phase default constructors (`Images()`, `SFX() = default`, `Assets() = default`) followed by `load(...)`.
- [ ] **Purify `AudioManager`** ([`src/game/app/AudioManager.hpp`](src/game/app/AudioManager.hpp), [`src/game/app/AudioManager.cpp`](src/game/app/AudioManager.cpp)):
  - Eliminate constructor disk I/O (it reads both volumes and then writes them back through the setters); inject initial `NormalizedVolume` values.
  - Remove the zombie default constructor and nullable raw `SFX*` / `SaveStore*` members. Make `sfx` private and expose `play(SfxId)`. Replace the 35-line `handle_event()` switch and 11-line volume setter repetition with lookup tables / `std::span<Sound>`.
  - Make `get_sfx_volume()` / `get_music_volume()` `const noexcept` (read cached memory, never disk); decouple disk writes from per-frame slider drags into an explicit `flush_settings()`.
  - Delete the empty out-of-line `AudioManager::update()`.
- [ ] **Fix `Animation` UB & Separate Loading from Playback** ([`src/framework/Animation.hpp`](src/framework/Animation.hpp), [`src/framework/Animation.cpp`](src/framework/Animation.cpp)):
  - Fix active UB: initialize `size_t m_frame_id = 0` (declared uninitialized in `Animation.hpp` and read in `Animation::update()` / `get_frame_index()`, which `GamePlay::update()` calls).
  - Remove the `Game*` dependency; pass `double dt` explicitly into `update(double dt)`.
  - Split into an immutable validated `AnimationClip` (filter regular image files, return `std::expected` instead of release-mode `assert` OOB crashes, store a contiguous `std::vector<Surface>` instead of per-frame `shared_ptr`) and a pure `AnimationPlayer` using the existing `PositiveFrameRate` ([`src/framework/Types.hpp`](src/framework/Types.hpp); precomputed `frame_duration`, `while` loop instead of `if`, inline trivial `noexcept` getters).
- [ ] **Decouple `src/framework/` from `src/game/`** ([`src/framework/Game.hpp`](src/framework/Game.hpp), [`src/framework/Game.cpp`](src/framework/Game.cpp)):
  - Remove the `game/app/{Assets,AudioManager,SaveData}.hpp` includes and the `assets`, `save_store`, `images`, `audio_manager` members from `Game`; move game-specific services onto `Sandtris` or an injected context, so that `src/framework/` can compile as a standalone CMake library (`sandtris_framework`) that `sandtris_core` links.
  - Remove the remaining `framework -> game` edge: `src/framework/Button.cpp` includes `game/app/TetrisEvent.hpp` (resolved together with the `Button` rewrite in Phase D).
- [ ] **Encapsulate `Game` & Decompose `main.cpp`** ([`src/framework/Game.hpp`](src/framework/Game.hpp), [`src/framework/Game.cpp`](src/framework/Game.cpp), [`src/game/app/Sandtris.hpp`](src/game/app/Sandtris.hpp), [`src/game/app/Sandtris.cpp`](src/game/app/Sandtris.cpp), [`src/main.cpp`](src/main.cpp)):
  - Delete dead `Sandtris::played`.
  - Wrap `sdlgame::init()` / `mixer::init()` / `quit()` in a scoped RAII `EngineRuntime` guard in `main()`; eliminate the `sdlgame::display::get_window_size()` side-effect hack in the `Sandtris` constructor.
  - Make `Game` members private; move `m_window_draw_offset` to a `Camera2D`/renderer component; replace the 4 loose nullable transition pointers (`m_out`, `m_in`, `m_next`, `m_command` — currently silently stranding transitions when `in == nullptr` and risking UB on empty `pop_back`) with a closed `std::variant<Idle, TransitionOut, TransitionIn>` state machine + `NotNullUniquePtr<Scene>`. Fix the `current_scene()` return type (`std::optional<const Scene *const>`) and inline `out_transitioning()`/`in_transitioning()` as `const noexcept`. Rename `pop_scene` -> `replace_scene`.
  - Decompose the 65-line `Sandtris::run()` into focused control-plane methods (`bootstrap_initial_scene`, `poll_and_dispatch_events`, `handle_window_event`, `tick_and_render_frame`). Debounce `save_window_info` (stop rewriting disk on every resize pixel) and throttle FPS `set_caption` updates using stack `std::format_to_n` (stop heap-allocating + WM IPC every frame). Pass an explicit `TimerManager` + sink into `print_bench_stat`.

---

## Phase D: UI Widget Collapse & Pure Value Controls
*Deletes 24 boilerplate files, kills per-frame atomic `shared_ptr` refcount churn, and fixes widget UB and side-effect leaks.*

- [ ] **Delete 24 Boilerplate Widget Subclass Files** (all under [`src/game/ui/`](src/game/ui/)):
  - Remove all 11 `*Button.{hpp,cpp}` pairs (22 files: `Start`, `Back`, `Credit`, `HTP`, `Menu`, `Option`, `PB`, `Pause`, `Quit`, `Resume`, `Retry` — eliminating 11 vtables, 22 cross-TU forwarding trampolines missing `override`, and public nullable `Game*` drilling).
  - Remove [`src/game/ui/OptionElement.hpp`](src/game/ui/OptionElement.hpp) and [`src/game/ui/OptionElement.cpp`](src/game/ui/OptionElement.cpp) (2 files: 3x byte-for-byte duplicated `draw()`, 5 forwarding trampolines).
  - Move `QuitButton`'s `sdlgame::quit(); exit(0);` (which currently bypasses all C++ destructors) to a clean `request_quit()` loop exit; move `RetryButton`'s `delete_grid_data()` and `FullscreenSlider`'s `load_window_info()` + `sdlgame::display::*` calls up to scene/app orchestration.
- [ ] **Rewrite `Button` as a Pure, `final` Value Type** ([`src/framework/Button.hpp`](src/framework/Button.hpp), [`src/framework/Button.cpp`](src/framework/Button.cpp)):
  - Remove `sdlgame::sprite::Sprite` inheritance (eliminates 72+ bytes of unused `Group` vectors + `enable_shared_from_this` and lets scenes store buttons by value).
  - Replace 4 `std::shared_ptr<Surface>` fields (eliminating per-frame atomic refcount churn `m_image = m_idle`) with a non-owning `std::array<const Surface*, 3>` validated non-null at construction; delete the zombie `Button()` and `set_images()`.
  - Replace split `hovering`/`prev_hovered`/`m_image` flags (fixing the drag-in click bug and stuck `m_click` visual bug) with `enum class ButtonState : uint8_t { Idle, Hovered, Pressed }`.
  - Inject `Vector2 mouse_pos` into `update`/`handle_event`; return `enum class ButtonAction : uint8_t { None, HoverEntered, Clicked }` (or invoke an injected `std::move_only_function<void()>`) instead of calling global `sdlgame::mouse::get_pos()` / `sdlgame::event::post()`. This also removes the `framework -> game/app/TetrisEvent.hpp` dependency.
- [ ] **Rewrite `Slider` as a Pure, `final` Value Type & Extract `ToggleSwitch`** ([`src/framework/Slider.hpp`](src/framework/Slider.hpp), [`src/framework/Slider.cpp`](src/framework/Slider.cpp)):
  - Make `Slider` a concrete `final` class with all fields `private`; move a unified `draw(RenderTarget&) const` directly onto `Slider` (it currently has pure-virtual `draw()` / `on_change_value()` and `protected` fields).
  - Eliminate the two-phase `"default label"` throwaway texture render + `set_color`/`set_label`; construct once from a `SliderSpec` (`PositiveFloat`, `NormalizedFloat` from [`src/framework/Types.hpp`](src/framework/Types.hpp), `SliderPalette`, `std::string_view label`) + the injected `const Font&` (it currently stores a non-const `Font&` reference member).
  - Inject `Vector2 mouse_pos` into `update`/`handle_event` instead of calling `sdlgame::mouse::get_pos()`; derive knob position from `NormalizedFloat` (fixes div-by-zero when `max_value == 0` and the `clamp` `hi < lo` UB when `slide_length < 0`).
  - Create a dedicated pure `ToggleSwitch` value widget (`bool checked`) replacing `FullscreenSlider` (fixes the LSP violation and float-equality toggle hack).

---

## Phase E: Scenes & State Machine Purification
*Removes `Game&` drilling, eliminates unnecessary `shared_ptr` scene members, and fixes active scene state-machine bugs.*

- [ ] **Purify `Scene` Interface** ([`src/framework/Scene.hpp`](src/framework/Scene.hpp), [`src/framework/Scene.cpp`](src/framework/Scene.cpp)):
  - Remove `public: Game &game`; inject narrow read/service interfaces (`const Images&`, `const Font&`, `AudioSink&`, etc.) at construction.
  - Update virtual signatures to `update(Seconds dt) -> SceneAction`, `draw(RenderTarget&) const`, `handle_event(const Event&) -> SceneAction`.
  - Delete `is_working()` polling; add explicit `on_enter()`, `on_pause()`, `on_resume()` lifecycle hooks driven by the scene stack.
- [ ] **Replace `SceneTransition` Hierarchy with `std::variant` & Fix Fade UB** ([`src/framework/SceneTransition.hpp`](src/framework/SceneTransition.hpp), [`src/framework/SceneTransition.cpp`](src/framework/SceneTransition.cpp), [`src/framework/scene_transitions.hpp`](src/framework/scene_transitions.hpp), [`src/framework/scene_transitions.cpp`](src/framework/scene_transitions.cpp)):
  - Collapse 4 heap-allocated virtual classes (`OutSwipeDown`, `InSwipeDown`, `OutFade`, `InFade`, all missing `override`) into `std::variant<SwipeTransition, FadeTransition>` parameterized by `Direction::In | Direction::Out` and `PositiveSeconds` (prevents div-by-zero; `PositiveSeconds` already exists in [`src/framework/Types.hpp`](src/framework/Types.hpp)).
  - Inject `ViewportSize` (already in `Types.hpp`) and `RenderTarget&` instead of querying global `sdlgame::display::get_width/height/surf()`.
  - Fix `OutFade`/`InFade` unclamped `uint8_t(cur_alpha)` overflow/underflow UB, move the GPU `fill()` out of `update()`, drop the wasteful full-screen `mask` render target, and replace per-frame `Color("black"s)` / `Color("none"s)` string lookups with `constexpr Color`.
- [ ] **Fix Critical Bugs & Decompose `GamePlay`** ([`src/game/scenes/GamePlay.hpp`](src/game/scenes/GamePlay.hpp), [`src/game/scenes/GamePlay.cpp`](src/game/scenes/GamePlay.cpp)):
  - Move the `m_blipcount == -1` transition out of `draw()` (fixes soft-lock on dropped frames / double-pop + disk I/O inside `draw()`) into `update(dt)` using a time-based `Seconds` timer (not a frame count) and `std::variant<CountdownState, ActiveState, PausedState, GameOverBlinkState, DoneState>`.
  - Stop calling `get_personal_best()`/`set_personal_best()` disk I/O on every `Scoring` event (cache in memory, flush on pause/end), fix the double `save_grid_data()` on pause, and stop calling `sdlgame::music::resume()` every frame.
  - Decompose the 44-line ctor and 43-line `update()` into single-abstraction helpers; store button/animations by value; delete the dead `m_next_color` and the broken pass-by-value `load_grid(Grid)` stub; initialize `m_color_flow1`/`m_color_flow2` to the starting sand color instead of leaving them default-constructed; hoist `constexpr Color` out of `redraw_next_shape()`.
- [ ] **Fix Remaining Scene Bugs & Eliminate `shared_ptr`/Disk-I/O Leakage**:
  - [`GameOver`](src/game/scenes/GameOver.hpp) / [`src/game/scenes/GameOver.cpp`](src/game/scenes/GameOver.cpp): Pass `GameOverSummary{final_score, previous_best, is_new_pb}` (the `"NEW PB !"` branch is unreachable while `get_personal_best()` is a stub); drop the dead `new_score`/`pb` members and persistence calls in the ctor; store buttons by value.
  - [`Pause`](src/game/scenes/Pause.hpp) / [`src/game/scenes/Pause.cpp`](src/game/scenes/Pause.cpp): Pre-render `"Progress will be save"` once at ctor instead of re-rasterizing via SDL_ttf on every hover edge; delete the dead `std::string message`; inject `const Font&`; store buttons by value.
  - [`SplashScreen`](src/framework/SplashScreen.hpp) / [`splash_screens`](src/game/scenes/splash_screens.cpp): Guard `handle_event()` against double `on_finish()` clicks; move `soft_wind_blow.play()` out of the ctor to `on_enter()`; remove the synchronous folder load and unchecked `.back()` UB in `StudioSC::on_finish`; collapse `StudioSC`/`SDLSC` into a data-driven `SplashSequenceScene`.
  - [`MainMenu`](src/game/scenes/MainMenu.hpp), [`Option`](src/game/scenes/Option.hpp), [`HowToPlay`](src/game/scenes/HowToPlay.hpp), [`Credit`](src/game/scenes/Credit.hpp), [`PersonalBest`](src/game/scenes/PersonalBest.hpp): Store all widgets by value (eliminate the remaining `shared_ptr`s + redundant `can_resume` flag); add the missing `override`s in `MainMenu`; inject persistence/font/settings instead of ctor disk I/O (`have_grid_data()`, `get_personal_best()`); align `Option::draw()` abstraction levels; compute `HowToPlay` scroll bounds from image/viewport dimensions; drop the dead `score` member in `PersonalBest`.

---

## Legacy / Subsequent Performance Phases (Execute After Phases B–E)

### Phase 1: Memory Lifecycle Determinism & RAII
These tasks establish a predictable memory model and prevent leaks before we optimize allocations.

- [x] **Smart Pointer Migration:** Finalize wrapping the remaining legacy raw pointers (especially those from SDL2) in `std::unique_ptr` with custom SDL deleters to enforce strict RAII.
- [ ] **Arena Allocator Core:** Implement the custom `std::pmr` Arena Allocator to manage game state memory contiguously.
- [ ] **Operator Overloading:** Overload `operator new` and `operator delete` to completely bypass the OS heap scheduler on the critical path, utilizing the arena allocator.

### Phase 2: Data-Oriented Design & Cache-line Optimization
These tasks focus on CPU cache efficiency (L1/L2 hits) for single-threaded performance improvements.

- [ ] **Struct of Arrays (SoA):** Refactor entity and component memory layouts (such as sand particles and grid cells) to enforce contiguous linear scans, replacing Arrays of Structs (AoS).
- [ ] **False Sharing Mitigation:** Utilize `alignas(64)` to force atomic counters and frequently updated independent variables onto discrete CPU cache lines.

### Phase 3: Concurrency & Event Sourcing
These tasks parallelize the architecture and establish lock-free communication between threads.

- [ ] **SPSC Ring Buffer:** Implement a single-producer, single-consumer lock-free ring buffer utilizing `std::atomic<size_t>` for event sourcing and state updates.
- [ ] **Memory Ordering:** Enforce correct C++ atomic memory semantics: use `std::memory_order_release` when updating the write index and `std::memory_order_acquire` when reading from the ring buffer.
- [ ] **Game Loop Refactoring:** Architect the simulation as a deterministic fold over the lock-free ring buffer of immutable structs, decoupling the physics simulation from the rendering loop.

## Notes
- As per project rules, any refactoring action must be done in a separate branch and verified before merging.
- Ensure that the refactored features are self-tested.
- Preserve legacy comments that are not strictly your own unless deemed necessary.
