#pragma once
#ifndef OPTION_BUTTON_HPP
#define OPTION_BUTTON_HPP

#include "framework/Button.hpp"
#include "framework/Game.hpp"
class OptionButton : public Button {
public:
  Game* game;
  OptionButton(Game &game);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void on_click();
};

#endif