#include "framework/scene_transitions.hpp"
#include <SDL_render.h>
#include <sdlgame/color.hpp>
#include <sdlgame/draw.hpp>
#include <sdlgame/math.hpp>
#include <sdlgame/rect.hpp>
#include <sdlgame/surface.hpp>

template <SDL_TextureAccess Ac> using Surface = sdlgame::surface::Surface<Ac>;
using sdlgame::color::Color;
using sdlgame::math::Vector2;
using sdlgame::rect::Rect;

using namespace std::string_literals;

OutSwipeDown::OutSwipeDown(double duration) : SceneTransition(duration) {
  vel = cur_height = 0;
  accelerate = (sdlgame::display::get_height() * 2 / (duration * duration));
}
void OutSwipeDown::update(double delta_time) {
  vel += accelerate * delta_time;
  time -= delta_time;
  if (time <= 0)
    isDone = 1;
  cur_height += vel * delta_time;
}
void OutSwipeDown::draw() {
  sdlgame::draw::rect(
      sdlgame::display::get_surf(), Color("black"s),
      Rect(0.0, 0.0, sdlgame::display::get_width(), cur_height));
}
InSwipeDown::InSwipeDown(double duration) : SceneTransition(duration) {
  vel = cur_height = 0;
  accelerate = (sdlgame::display::get_height() * 2) / duration / duration;
}
void InSwipeDown::update(double delta_time) {
  vel += accelerate * delta_time;
  time -= delta_time;
  if (time <= 0)
    isDone = 1;

  cur_height += vel * delta_time;
}
void InSwipeDown::draw() {
  sdlgame::draw::rect(sdlgame::display::get_surf(), Color("black"s),
                      Rect(0.0, cur_height, sdlgame::display::get_width(),
                           sdlgame::display::get_height()));
}

OutFade::OutFade(double duration) : SceneTransition(duration) {
  mask = Surface<SDL_TEXTUREACCESS_TARGET>(
      static_cast<int>(sdlgame::display::get_width()),
      static_cast<int>(sdlgame::display::get_height()));
  cur_color = Color("none"s);
  mask.fill(cur_color);
  vel = 255 / duration;
  cur_alpha = 0;
}
void OutFade::update(double delta_time) {
  cur_alpha += vel * delta_time;
  cur_color.a = uint8_t(cur_alpha);
  time -= delta_time;
  mask.fill(cur_color);
  if (time <= 0) {
    isDone = 1;
  }
}
void OutFade::draw() { sdlgame::display::get_surf().blit(mask, Vector2()); }

InFade::InFade(double duration) : SceneTransition(duration) {
  mask = Surface<SDL_TEXTUREACCESS_TARGET>(
      static_cast<int>(sdlgame::display::get_width()),
      static_cast<int>(sdlgame::display::get_height()));
  cur_color = Color("black"s);
  mask.fill(cur_color);
  vel = -255 / duration;
  cur_alpha = 255;
}
void InFade::update(double delta_time) {
  cur_alpha += vel * delta_time;
  cur_color.a = uint8_t(cur_alpha);
  time -= delta_time;
  mask.fill(cur_color);
  if (time <= 0) {
    isDone = 1;
  }
}
void InFade::draw() { sdlgame::display::get_surf().blit(mask, Vector2()); }
