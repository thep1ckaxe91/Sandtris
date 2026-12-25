#pragma once
#ifndef BACKBUTTON_HPP
#define BACKBUTTON_HPP
#include "framework/Button.hpp"
#include "framework/Game.hpp"

class BackButton : public Button {
public:
  Game* game;

  BackButton(Game &game);
  void on_click();
  void handle_event(const sdlgame::event::Event &event);
  void update();
};

#endif