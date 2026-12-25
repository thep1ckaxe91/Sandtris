#pragma once
#ifndef TETRIMINOES_HPP
#define TETRIMINOES_HPP

#include "game/sim/Tetrimino.hpp"
#include <cstdint>
#include <random>

namespace sandtris {

template <std::uniform_random_bit_generator Rng>
[[nodiscard]] inline Tetrimino random_tetrimino(Rng &rng) noexcept { // uint16 since uniform_int_dist for uint8 is UB
  std::uniform_int_distribution<std::uint16_t> type_dist(
      0, static_cast<std::uint16_t>(kTetriminoTypeCount - 1));
  std::uniform_int_distribution<std::uint16_t> color_dist(0, 3);
  return Tetrimino(static_cast<TetriminoType>(type_dist(rng)),
                   static_cast<SandColor>(color_dist(rng)));
}

} // namespace sandtris

#endif
