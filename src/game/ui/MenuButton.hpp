#pragma once
#ifndef MENUBUTTON_HPP
#define MENUBUTTON_HPP
#include "framework/Button.hpp"
#include "framework/Game.hpp"

class MenuButton : public Button {
public:
  Game* game;
  MenuButton(Game &game);

  void on_click();
  void handle_event(const sdlgame::event::Event &event);
  void update();
};
#endif