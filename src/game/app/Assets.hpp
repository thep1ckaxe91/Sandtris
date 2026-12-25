#pragma once
#ifndef SANDTRIS_ASSETS_HPP
#define SANDTRIS_ASSETS_HPP

#include "game/app/Images.hpp"
#include "game/app/SFX.hpp"
#include <filesystem>
#include <sdlgame/font.hpp>
#include <string_view>

namespace sandtris::assets {

inline constexpr std::string_view kMainFont = "fonts/sandtris pixel.ttf";
inline constexpr std::string_view kIcon = "image/icon/icon.png";
inline constexpr std::string_view kMainMenuMusic =
    "audio/music/mainmenu_theme_loop.mp3";
inline constexpr std::string_view kGamePlayMusic =
    "audio/music/tetris_theme_loop_instrument.mp3";
inline constexpr std::string_view kSplashStudioDir =
    "animations/splash/studio";
inline constexpr std::string_view kSplashSdlDir = "animations/splash/sdl";
inline constexpr std::string_view kChangeNextShapeDir =
    "animations/change_next_shape";
inline constexpr std::string_view kCountDownDir = "animations/count_down";
inline constexpr std::string_view kSaveDir = "save";

} // namespace sandtris::assets

struct Assets {
  std::filesystem::path root;
  Images images;
  SFX sfx;
  sdlgame::font::Font main_font;

  Assets() = default;
  explicit Assets(std::filesystem::path asset_root);
};

#endif
