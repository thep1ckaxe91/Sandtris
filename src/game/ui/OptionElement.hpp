#pragma once
#ifndef OPTION_ELEMENT_HPP
#define OPTION_ELEMENT_HPP
#include "framework/Game.hpp"
#include "framework/Slider.hpp"

class SFXVolumeSlider : public Slider {
public:
  Game &game;
  SFXVolumeSlider(Game &game, sdlgame::math::Vector2 start_pos, float start_val,
                  float length, float max_val);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void draw();
  void on_change_value();
};

class MusicVolumeSlider : public Slider {
public:
  Game &game;
  MusicVolumeSlider(Game &game, sdlgame::math::Vector2 start_pos,
                    float start_val, float length, float max_val);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void draw();
  void on_change_value();
};

class FullscreenSlider : public Slider {
public:
  Game &game;
  FullscreenSlider(Game &game, sdlgame::math::Vector2 start_pos,
                   float start_val, float length, float max_val);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void draw();
  void on_change_value();
};

#endif