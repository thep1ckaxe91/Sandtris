#pragma once
#ifndef TETRIMINOES_HPP
#define TETRIMINOES_HPP

#include "Tetrimino.hpp"
#include <cstdint>
#include <random>

namespace sandtris {

template <std::uniform_random_bit_generator Rng>
[[nodiscard]] inline Tetrimino random_tetrimino(Rng &rng) noexcept {
  std::uniform_int_distribution<std::uint8_t> type_dist(
      0, static_cast<std::uint8_t>(kTetriminoTypeCount - 1));
  std::uniform_int_distribution<std::uint8_t> color_dist(0, 3);
  return Tetrimino(static_cast<TetriminoType>(type_dist(rng)),
                   static_cast<SandColor>(color_dist(rng)));
}

} // namespace sandtris

#endif
