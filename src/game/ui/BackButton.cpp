#include "game/ui/BackButton.hpp"
#include "framework/Game.hpp"
#include "framework/scene_transitions.hpp"
#include <memory>

BackButton::BackButton(Game &g) : game(&g) {
  set_images(game->images.back_button_idle, game->images.back_button_hover,
             game->images.back_button_click);
}
void BackButton::handle_event(const sdlgame::event::Event &event) {
  Button::handle_event(event);
}
void BackButton::on_click() {
  auto out = std::make_unique<OutFade>(0.5);
  auto in = std::make_unique<InFade>(0.5);
  game->remove_scene(std::move(out), std::move(in));
}
void BackButton::update() { Button::update(); }