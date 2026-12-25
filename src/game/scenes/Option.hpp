#pragma once
#ifndef OPTION_HPP
#define OPTION_HPP

#include "game/ui/BackButton.hpp"
#include "framework/Game.hpp"
#include "game/ui/OptionElement.hpp"
#include "framework/Scene.hpp"
#include <memory>

class Option : public Scene {
  std::shared_ptr<BackButton> back_button;
  std::shared_ptr<SFXVolumeSlider> sfx_slider;
  std::shared_ptr<MusicVolumeSlider> music_slider;
  std::shared_ptr<FullscreenSlider> fs_slider;
public:
  Option(Game &game);
  void update() override;
  void handle_event(const sdlgame::event::Event &event) override;
  void draw() override;
};
#endif
