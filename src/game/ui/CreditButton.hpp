#pragma once
#ifndef CREDIT_BUTTON_HPP
#define CREDIT_BUTTON_HPP

#include "framework/Button.hpp"
#include "framework/Game.hpp"
class CreditButton : public Button {
public:
  Game *game;

  CreditButton(Game &game);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void on_click();
};

#endif
