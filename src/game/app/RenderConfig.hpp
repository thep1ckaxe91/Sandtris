#pragma once
#ifndef SANDTRIS_RENDER_CONFIG_HPP
#define SANDTRIS_RENDER_CONFIG_HPP

#include "game/sim/Sand.hpp"
#include "game/sim/SimConfig.hpp"
#include <array>
#include <sdlgame/color.hpp>
#include <sdlgame/math.hpp>
#include <sdlgame/rect.hpp>

namespace sandtris::render {

inline constexpr int kResolutionWidth = 160;
inline constexpr int kResolutionHeight = 144;
inline constexpr int kMaxFps = 10000;
inline constexpr int kFontSize = 12;

inline constexpr sdlgame::color::Color kRedSand{220, 20, 60, 255};
inline constexpr sdlgame::color::Color kGreenSand{34, 139, 34, 255};
inline constexpr sdlgame::color::Color kYellowSand{255, 215, 0, 255};
inline constexpr sdlgame::color::Color kBlueSand{30, 144, 255, 255};

inline constexpr std::array<sdlgame::color::Color, 4> kSandPalette{
    kRedSand, kYellowSand, kBlueSand, kGreenSand};

inline constexpr std::array<sdlgame::color::Color, 6> kCellPalette{
    sdlgame::color::Color{0, 0, 0, 0}, kRedSand, kYellowSand,
    kBlueSand,                         kGreenSand,
    sdlgame::color::Color{0, 0, 0, 0}};

[[nodiscard]] constexpr sdlgame::color::Color
color_for(sandtris::SandColor c) noexcept {
  return kSandPalette[static_cast<std::size_t>(c)];
}

[[nodiscard]] constexpr sdlgame::color::Color
color_for(sandtris::CellKind k) noexcept {
  return kCellPalette[static_cast<std::size_t>(k)];
}

struct RectSpec {
  int x;
  int y;
  int w;
  int h;

  [[nodiscard]] sdlgame::rect::Rect to_rect() const { return {x, y, w, h}; }
};

inline constexpr sdlgame::math::Vector2 kSpawnPos{40, -32};
inline constexpr RectSpec kLeftBarrier{8, -32, 8, kResolutionHeight + 32};
inline constexpr RectSpec kRightBarrier{16 + sim::kGridWidth, -32, 8,
                                        kResolutionHeight + 32};

} // namespace sandtris::render

#endif
