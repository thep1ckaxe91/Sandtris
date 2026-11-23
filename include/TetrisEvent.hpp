#pragma once
/**
 * All user event must define here
 */
#ifndef TETRIS_EVENT_HPP
#define TETRIS_EVENT_HPP

#include <cstdint>
#include <sdlgame/constants.hpp>
#include <type_traits>

namespace sandtris {

struct SimTickEvents {
  std::uint32_t cleared_cells = 0;
  bool merged = false;
  bool game_over = false;
  bool slammed = false;
};
static_assert(std::is_trivially_copyable_v<SimTickEvents>);

// just custom user event, all event here is offset from sdlgame::USEREVENT
enum class AppEvent : std::uint32_t {
  Merging = sdlgame::USEREVENT + 1,
  Scoring = sdlgame::USEREVENT + 2,
  GameOver = sdlgame::USEREVENT + 3,
  ButtonHover = sdlgame::USEREVENT + 4,
  ButtonClick = sdlgame::USEREVENT + 5,
  Rotate = sdlgame::USEREVENT + 6,
  SceneTransOut = sdlgame::USEREVENT + 7,
  SceneTransIn = sdlgame::USEREVENT + 8,
  CountDown = sdlgame::USEREVENT + 9,
  CountDownStart = sdlgame::USEREVENT + 10,
  Slam = sdlgame::USEREVENT + 11,
  GamePause = sdlgame::USEREVENT + 12,
};

[[nodiscard]] constexpr std::uint32_t to_sdl_event(AppEvent e) noexcept {
  return static_cast<std::uint32_t>(e);
}

} // namespace sandtris

#endif
