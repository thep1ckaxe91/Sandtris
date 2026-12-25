#pragma once
#ifndef BUTTON_HPP
#define BUTTON_HPP

#include <SDL_render.h>
#include <memory>
#include <sdlgame/event.hpp>
#include <sdlgame/sprite.hpp>
#include <sdlgame/surface.hpp>

class Button : public sdlgame::sprite::Sprite {
public:
  std::shared_ptr<sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC>> m_idle{};
  std::shared_ptr<sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC>>
      m_hover{};
  std::shared_ptr<sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC>>
      m_click{};
  bool hovering{false};
  bool prev_hovered{false};
  Button() = default;
  virtual void on_click() = 0;
  void set_images(
      const std::shared_ptr<sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC>>
          &idle,
      const std::shared_ptr<sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC>>
          &hover,
      const std::shared_ptr<sdlgame::surface::Surface<SDL_TEXTUREACCESS_STATIC>>
          &click);
  virtual void handle_event(const sdlgame::event::Event &event);
  virtual void update();
};

#endif
