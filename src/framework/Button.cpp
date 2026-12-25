#include "framework/Button.hpp"
#include "game/app/TetrisEvent.hpp"
#include <sdlgame/mouse.hpp>
#include <sdlgame/surface.hpp>

using sdlgame::surface::Surface;

void Button::set_images(
    const std::shared_ptr<Surface<SDL_TEXTUREACCESS_STATIC>> &idle,
    const std::shared_ptr<Surface<SDL_TEXTUREACCESS_STATIC>> &hover,
    const std::shared_ptr<Surface<SDL_TEXTUREACCESS_STATIC>> &click) {
  m_idle = idle;
  m_hover = hover;
  m_click = click;
  m_image = idle;
  m_rect = m_image->get_rect();
}

void Button::handle_event(const sdlgame::event::Event &event) {
  if (event.type == sdlgame::MOUSEBUTTONDOWN && hovering) {
    m_image = m_click;
  } else if (event.type == sdlgame::MOUSEBUTTONUP && hovering) {
    sdlgame::event::post(sandtris::to_sdl_event(sandtris::AppEvent::ButtonClick));
    on_click();
  }
}
void Button::update() {
  sdlgame::math::Vector2 mouse_pos = sdlgame::mouse::get_pos();
  if (m_rect.collidepoint(mouse_pos))
    hovering = 1;
  else {
    m_image = m_idle;
    hovering = 0;
  }
  if (hovering && !prev_hovered) {
    m_image = m_hover;
    sdlgame::event::post(sandtris::to_sdl_event(sandtris::AppEvent::ButtonHover));
  }
  prev_hovered = hovering;
}