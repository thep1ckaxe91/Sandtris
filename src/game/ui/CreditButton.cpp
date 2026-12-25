#include "game/ui/CreditButton.hpp"
#include "game/scenes/Credit.hpp"
#include "framework/scene_transitions.hpp"
#include <memory>

CreditButton::CreditButton(Game &g) : game(&g) {
  set_images(game->images.credit_button_idle, game->images.credit_button_hover,
             game->images.credit_button_click);
}

void CreditButton::update() { Button::update(); }
void CreditButton::handle_event(const sdlgame::event::Event &event) {
  Button::handle_event(event);
}
void CreditButton::on_click() {
  auto in = std::make_unique<InFade>(1);
  auto out = std::make_unique<OutFade>(1);
  auto next = std::make_unique<Credit>(*game);
  game->add_scene(std::move(out), std::move(next), std::move(in));
}
