#pragma once
#ifndef PAUSE_HPP
#define PAUSE_HPP

#include "game/ui/BackButton.hpp"
#include "game/ui/MenuButton.hpp"
#include "game/ui/OptionButton.hpp"
#include "game/ui/RetryButton.hpp"
#include "framework/Scene.hpp"
#include <memory>
#include <sdlgame/font.hpp>
#include <sdlgame/surface.hpp>

class Pause : public Scene {
  std::shared_ptr<MenuButton> menu_button;
  std::string message;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC> message_surf;
  sdlgame::rect::Rect message_rect;
  std::shared_ptr<OptionButton> option_button;
  std::shared_ptr<RetryButton> retry_button;
  std::shared_ptr<BackButton> back_button;

public:
  Pause(Game &game);
  void render_message(const std::string &new_message);
  void display_message();
  void update() override;
  void handle_event(const sdlgame::event::Event &event) override;
  void draw() override;
};

#endif
