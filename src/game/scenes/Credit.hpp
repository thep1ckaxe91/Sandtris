#pragma once
#ifndef CREDIT_HPP
#define CREDIT_HPP

#include "game/ui/BackButton.hpp"
#include "framework/Game.hpp"
#include "framework/Scene.hpp"
#include <memory>

class Credit : public Scene {
  constexpr static sdlgame::math::Vector2 bb_pos = sdlgame::math::Vector2(123, 123);
  std::shared_ptr<BackButton> back_button;
public:
  Credit(Game &game);
  void handle_event(const sdlgame::event::Event &event) override;
  void update() override;
  void draw() override;
};

#endif
