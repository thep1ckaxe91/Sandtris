#pragma once
#ifndef GAMEOVER_HPP
#define GAMEOVER_HPP

#include "game/ui/MenuButton.hpp"
#include "game/ui/RetryButton.hpp"
#include "framework/Scene.hpp"
#include <SDL_render.h>
#include <memory>
#include <sdlgame/font.hpp>
#include <sdlgame/rect.hpp>
#include <sdlgame/surface.hpp>

class GameOver : public Scene {
  std::shared_ptr<MenuButton> menu;
  std::shared_ptr<RetryButton> retry;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC> new_score_surf;
  sdlgame::rect::Rect new_score_rect;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC> pb_surf;
  sdlgame::rect::Rect pb_rect;
  int new_score;
  int pb;

public:
  GameOver(Game &game, int new_score);
  void handle_event(const sdlgame::event::Event &event) override;
  void update() override;
  void draw() override;
};
#endif
