#pragma once
#ifndef PAUSE_BUTTON_HPP
#define PAUSE_BUTTON_HPP

#include "framework/Button.hpp"
#include "framework/Game.hpp"

class PauseButton : public Button {
public:
  Game* game;
  PauseButton(Game &game);

  void on_click();
  void update();
  void handle_event(const sdlgame::event::Event &event);
};

#endif