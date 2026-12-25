#include "game/ui/HTPButton.hpp"
#include "game/scenes/HowToPlay.hpp"
#include "framework/scene_transitions.hpp"
#include <memory>

HTPButton::HTPButton(Game &g) : game(&g) {
  set_images(game->images.htp_button_idle, game->images.htp_button_hover,
             game->images.htp_button_click);
}

void HTPButton::update() { Button::update(); }
void HTPButton::handle_event(const sdlgame::event::Event &event) {
  Button::handle_event(event);
}
void HTPButton::on_click() {
  auto in = std::make_unique<InFade>(1);
  auto out = std::make_unique<OutFade>(1);
  auto next = std::make_unique<HowToPlay>(*game);
  game->add_scene(std::move(out), std::move(next), std::move(in));
}
