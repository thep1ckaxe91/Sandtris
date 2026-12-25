#pragma once
#ifndef PERSONAL_BEST_HPP
#define PERSONAL_BEST_HPP

#include "game/ui/BackButton.hpp"
#include "framework/Game.hpp"
#include "framework/Scene.hpp"
#include <memory>
#include <sdlgame/math.hpp>
#include <sdlgame/surface.hpp>

class PersonalBest : public Scene {
  constexpr static sdlgame::math::Vector2 pb_center =
      sdlgame::math::Vector2(81, 79);
  constexpr static sdlgame::math::Vector2 bb_pos =
      sdlgame::math::Vector2(66, 103);

  sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC> pb_surf;
  sdlgame::rect::Rect pb_rect;
  std::shared_ptr<BackButton> back_button;
  int score;

public:
  PersonalBest(Game &game);
  void update() override;
  void draw() override;
  void handle_event(const sdlgame::event::Event &event) override;
};

#endif
