#pragma once
#ifndef SANDTRIS_TYPES_HPP
#define SANDTRIS_TYPES_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <expected>
#include <type_traits>

namespace sandtris {

enum class InvariantError : std::uint8_t {
  NotFinite,
  NotPositive,
  OutOfRange,
};

class PositiveFloat {
  float m_value;
  constexpr explicit PositiveFloat(float v) noexcept : m_value(v) {}

public:
  [[nodiscard]] static constexpr std::expected<PositiveFloat, InvariantError>
  create(float v) noexcept {
    if (!std::isfinite(v)) {
      return std::unexpected(InvariantError::NotFinite);
    }
    if (v <= 0.0f) {
      return std::unexpected(InvariantError::NotPositive);
    }
    return PositiveFloat(v);
  }

  [[nodiscard]] constexpr float value() const noexcept { return m_value; }
};
static_assert(std::is_trivially_copyable_v<PositiveFloat>);

class NormalizedFloat {
  float m_value;
  constexpr explicit NormalizedFloat(float v) noexcept : m_value(v) {}

public:
  [[nodiscard]] static constexpr std::expected<NormalizedFloat, InvariantError>
  create(float v) noexcept {
    if (!std::isfinite(v)) {
      return std::unexpected(InvariantError::NotFinite);
    }
    if (v < 0.0f || v > 1.0f) {
      return std::unexpected(InvariantError::OutOfRange);
    }
    return NormalizedFloat(v);
  }

  [[nodiscard]] static constexpr std::expected<NormalizedFloat, InvariantError>
  clamped(float v) noexcept {
    if (!std::isfinite(v)) {
      return std::unexpected(InvariantError::NotFinite);
    }
    return NormalizedFloat(std::clamp(v, 0.0f, 1.0f));
  }

  [[nodiscard]] constexpr float value() const noexcept { return m_value; }
};
static_assert(std::is_trivially_copyable_v<NormalizedFloat>);

class NormalizedVolume {
  float m_value;
  constexpr explicit NormalizedVolume(float v) noexcept : m_value(v) {}

public:
  [[nodiscard]] static constexpr std::expected<NormalizedVolume, InvariantError>
  create(float v) noexcept {
    if (!std::isfinite(v)) {
      return std::unexpected(InvariantError::NotFinite);
    }
    return NormalizedVolume(std::clamp(v, 0.0f, 1.0f));
  }

  [[nodiscard]] constexpr float value() const noexcept { return m_value; }
};
static_assert(std::is_trivially_copyable_v<NormalizedVolume>);

class PositiveSeconds {
  double m_value;
  constexpr explicit PositiveSeconds(double v) noexcept : m_value(v) {}

public:
  [[nodiscard]] static constexpr std::expected<PositiveSeconds, InvariantError>
  create(double v) noexcept {
    if (!std::isfinite(v)) {
      return std::unexpected(InvariantError::NotFinite);
    }
    if (v <= 0.0) {
      return std::unexpected(InvariantError::NotPositive);
    }
    return PositiveSeconds(v);
  }

  [[nodiscard]] constexpr double value() const noexcept { return m_value; }
};
static_assert(std::is_trivially_copyable_v<PositiveSeconds>);

class PositiveFrameRate {
  std::uint32_t m_hz;
  double m_frame_duration;
  constexpr PositiveFrameRate(std::uint32_t hz, double duration) noexcept
      : m_hz(hz), m_frame_duration(duration) {}

public:
  [[nodiscard]] static constexpr std::expected<PositiveFrameRate,
                                               InvariantError>
  create(std::uint32_t hz) noexcept {
    if (hz == 0) {
      return std::unexpected(InvariantError::NotPositive);
    }
    return PositiveFrameRate(hz, 1.0 / static_cast<double>(hz));
  }

  [[nodiscard]] constexpr std::uint32_t hz() const noexcept { return m_hz; }
  [[nodiscard]] constexpr double frame_duration() const noexcept {
    return m_frame_duration;
  }
};
static_assert(std::is_trivially_copyable_v<PositiveFrameRate>);

class ViewportSize {
  int m_width;
  int m_height;
  constexpr ViewportSize(int w, int h) noexcept : m_width(w), m_height(h) {}

public:
  [[nodiscard]] static constexpr std::expected<ViewportSize, InvariantError>
  create(int w, int h) noexcept {
    if (w <= 0 || h <= 0) {
      return std::unexpected(InvariantError::NotPositive);
    }
    return ViewportSize(w, h);
  }

  [[nodiscard]] constexpr int width() const noexcept { return m_width; }
  [[nodiscard]] constexpr int height() const noexcept { return m_height; }
};
static_assert(std::is_trivially_copyable_v<ViewportSize>);

} // namespace sandtris

#endif
