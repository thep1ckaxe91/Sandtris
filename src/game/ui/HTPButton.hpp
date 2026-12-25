#pragma once
#ifndef HTP_BUTTON_HPP
#define HTP_BUTTON_HPP

#include "framework/Button.hpp"
#include "framework/Game.hpp"
class HTPButton : public Button {
public:
  Game *game;
  HTPButton(Game &game);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void on_click();
};

#endif
