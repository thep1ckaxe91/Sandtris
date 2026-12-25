#include "game/app/SFX.hpp"
#include <sdlgame/mixer.hpp>

void SFX::load(const std::filesystem::path &asset_root) {
  using sdlgame::mixer::Sound;
  const std::filesystem::path sfx_dir = asset_root / "audio" / "sfx";

  button_click = Sound(sfx_dir / "button_click.wav");
  button_hover = Sound(sfx_dir / "button_hover.wav");
  count_down = Sound(sfx_dir / "count_down.wav");
  count_down_start = Sound(sfx_dir / "count_down_start.wav");
  game_over = Sound(sfx_dir / "game_over.wav");
  merge = Sound(sfx_dir / "merge.wav");
  rotate = Sound(sfx_dir / "rotate.wav");
  scoring = Sound(sfx_dir / "scoring.wav");
  transition_in = Sound(sfx_dir / "transition_in.wav");
  transition_out = Sound(sfx_dir / "transition_out.wav");
  soft_wind_blow = Sound(sfx_dir / "soft_wind_blow.wav");
}
