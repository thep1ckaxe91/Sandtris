#pragma once
#ifndef SANDTRIS_SIM_CONFIG_HPP
#define SANDTRIS_SIM_CONFIG_HPP

#include <array>
#include <utility>

namespace sandtris::sim {

inline constexpr int kBlockSize = 8;
inline constexpr int kGridWidth = 80;
inline constexpr int kSpawnMargin = 32;
inline constexpr int kGridHeight =
    144 + kSpawnMargin; // the +32 is for the area tetrimino spawn, every
                        // update only apply to those in this range
inline constexpr int kGridX = 16;
inline constexpr int kGridY = -32;
inline constexpr int kTetriminoEdge = 4 * kBlockSize;

inline constexpr std::array<std::pair<int, int>, 4> kCardinalDirs{
    {{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};

struct PhysicsConfig {
  double fall_speed_pps = 40.0;
  double fast_fall_speed_pps = 80.0;
  double sideway_move_speed_pps = 100.0;
  int max_step_range = 3;
};

inline constexpr PhysicsConfig kDefaultPhysics{};

} // namespace sandtris::sim

#endif
