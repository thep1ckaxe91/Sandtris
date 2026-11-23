#pragma once
#ifndef SAND_HPP
#define SAND_HPP

#include <cstdint>
#include <optional>
#include <type_traits>

namespace sandtris {

enum class CellKind : std::uint8_t {
  Empty = 0,
  Red = 1,
  Yellow = 2,
  Blue = 3,
  Green = 4,
  Wall = 5,
};

enum class SandColor : std::uint8_t {
  Red = 0,
  Yellow = 1,
  Blue = 2,
  Green = 3,
};

[[nodiscard]] constexpr CellKind to_cell_kind(SandColor color) noexcept {
  return static_cast<CellKind>(static_cast<std::uint8_t>(color) + 1);
}

[[nodiscard]] constexpr std::optional<CellKind>
parse_cell_kind(std::uint8_t raw) noexcept {
  if (raw <= static_cast<std::uint8_t>(CellKind::Wall)) {
    return static_cast<CellKind>(raw);
  }
  return std::nullopt;
}

[[nodiscard]] constexpr std::optional<SandColor>
parse_sand_color(std::uint8_t raw) noexcept {
  if (raw <= static_cast<std::uint8_t>(SandColor::Green)) {
    return static_cast<SandColor>(raw);
  }
  return std::nullopt;
}

struct Sand { // 2 byte expected
  CellKind kind;
  std::uint8_t color_offset_rgb;
  // uint8_t inertia;
};

static_assert(sizeof(Sand) == 2);
static_assert(std::is_trivially_copyable_v<Sand>);
static_assert(std::is_trivially_default_constructible_v<Sand>);

} // namespace sandtris

#endif
