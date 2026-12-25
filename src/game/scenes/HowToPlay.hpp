#pragma once
#ifndef HOW_TO_PLAY_HPP
#define HOW_TO_PLAY_HPP

#include "game/ui/BackButton.hpp"
#include "framework/Game.hpp"
#include "framework/Scene.hpp"
#include <memory>

class HowToPlay : public Scene {
  constexpr static sdlgame::math::Vector2 bb_pos = sdlgame::math::Vector2(123, 123);
  std::shared_ptr<BackButton> back_button;
  double height_pos;
public:
  HowToPlay(Game &game);
  void handle_event(const sdlgame::event::Event &event) override;
  void update() override;
  void draw() override;
};

#endif
