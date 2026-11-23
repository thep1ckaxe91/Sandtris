#pragma once
#ifndef TETRIMINO_HPP
#define TETRIMINO_HPP

#include "Sand.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <type_traits>
#include <utility>

namespace sandtris {

enum class TetriminoType : std::uint8_t {
  I = 0,
  O = 1,
  T = 2,
  S = 3,
  Z = 4,
  J = 5,
  L = 6,
};

inline constexpr std::size_t kTetriminoTypeCount = 7;

[[nodiscard]] constexpr std::optional<TetriminoType>
parse_tetrimino_type(std::uint8_t raw) noexcept {
  if (raw < kTetriminoTypeCount) {
    return static_cast<TetriminoType>(raw);
  }
  return std::nullopt;
}

struct BlockOffset {
  std::uint8_t col;
  std::uint8_t row;
};
static_assert(std::is_trivially_copyable_v<BlockOffset>);

struct ColBounds {
  std::uint8_t min_col;
  std::uint8_t max_col;
};
static_assert(std::is_trivially_copyable_v<ColBounds>);

/**
 * 1 bit is for 1 cell,
 * 1 mean there are thing to draw, 0 mean nothing
 * For better image, this is the T shape :
 * 0100
 * 1100
 * 0100
 * 0000
 * =0100 1100 0100 0000
 * =0x4c40
 */
inline constexpr std::array<std::array<std::uint16_t, 4>, kTetriminoTypeCount>
    kShapeMasks{{
        {0x00f0, 0x2222, 0x00f0, 0x2222}, // I
        {0x0660, 0x0660, 0x0660, 0x0660}, // O
        {0x0e40, 0x4c40, 0x4e00, 0x4640}, // T
        {0x06c0, 0x4620, 0x06c0, 0x4620}, // S
        {0x0c60, 0x2640, 0x0c60, 0x2640}, // Z
        {0x0e20, 0x44c0, 0x8e00, 0x6440}, // J
        {0x0e80, 0xc440, 0x2e00, 0x4460}, // L
    }};

namespace detail {
consteval std::array<std::array<std::array<BlockOffset, 4>, 4>,
                     kTetriminoTypeCount>
build_shape_blocks() {
  std::array<std::array<std::array<BlockOffset, 4>, 4>, kTetriminoTypeCount>
      result{};
  for (std::size_t t = 0; t < kTetriminoTypeCount; ++t) {
    for (std::size_t r = 0; r < 4; ++r) {
      std::size_t idx = 0;
      const std::uint16_t m = kShapeMasks[t][r];
      for (std::uint8_t row = 0; row < 4; ++row) {
        for (std::uint8_t col = 0; col < 4; ++col) {
          if ((m >> (15 - row * 4 - col)) & 1U) {
            result[t][r][idx++] = BlockOffset{col, row};
          }
        }
      }
    }
  }
  return result;
}

consteval std::array<std::array<ColBounds, 4>, kTetriminoTypeCount>
build_shape_bounds() {
  std::array<std::array<ColBounds, 4>, kTetriminoTypeCount> result{};
  for (std::size_t t = 0; t < kTetriminoTypeCount; ++t) {
    for (std::size_t r = 0; r < 4; ++r) {
      std::uint8_t lo = 3;
      std::uint8_t hi = 0;
      const std::uint16_t m = kShapeMasks[t][r];
      for (std::uint8_t row = 0; row < 4; ++row) {
        for (std::uint8_t col = 0; col < 4; ++col) {
          if ((m >> (15 - row * 4 - col)) & 1U) {
            if (col < lo)
              lo = col;
            if (col > hi)
              hi = col;
          }
        }
      }
      result[t][r] = ColBounds{lo, hi};
    }
  }
  return result;
}
} // namespace detail

inline constexpr auto kShapeBlocks = detail::build_shape_blocks();
inline constexpr auto kShapeBounds = detail::build_shape_bounds();

/**
 * When a Tetrimino falling, it not appear in the grid yet,
 * it appear differenctly and control by Tetrimino Controller
 */
class Tetrimino {
  TetriminoType m_type = TetriminoType::I;
  SandColor m_color = SandColor::Red;
  std::uint8_t m_rotation = 0;

public:
  constexpr Tetrimino() = default;
  constexpr Tetrimino(TetriminoType type, SandColor color,
                      std::uint8_t rotation = 0) noexcept
      : m_type(type), m_color(color),
        m_rotation(static_cast<std::uint8_t>(rotation & 3U)) {}

  constexpr void rotate_cw() noexcept {
    m_rotation = static_cast<std::uint8_t>((m_rotation + 1U) & 3U);
  }

  constexpr void set_rotation(std::uint8_t rotation) noexcept {
    m_rotation = static_cast<std::uint8_t>(rotation & 3U);
  }

  [[nodiscard]] constexpr TetriminoType type() const noexcept { return m_type; }
  [[nodiscard]] constexpr SandColor color() const noexcept { return m_color; }
  [[nodiscard]] constexpr std::uint8_t rotation() const noexcept {
    return m_rotation;
  }
  [[nodiscard]] constexpr std::uint16_t mask() const noexcept {
    return kShapeMasks[std::to_underlying(m_type)][m_rotation];
  }
  [[nodiscard]] constexpr const std::array<BlockOffset, 4> &
  blocks() const noexcept {
    return kShapeBlocks[std::to_underlying(m_type)][m_rotation];
  }
  [[nodiscard]] constexpr ColBounds col_bounds() const noexcept {
    return kShapeBounds[std::to_underlying(m_type)][m_rotation];
  }
};

static_assert(sizeof(Tetrimino) == 3);
static_assert(std::is_trivially_copyable_v<Tetrimino>);

} // namespace sandtris

#endif
