#pragma once
#ifndef QUITBUTTON_HPP
#define QUITBUTTON_HPP
#include "framework/Button.hpp"
#include "framework/Game.hpp"
class QuitButton : public Button {
public:
  Game* game;
  QuitButton(Game &game);

  void on_click();
  void handle_event(const sdlgame::event::Event &event);
  void update();
};

#endif