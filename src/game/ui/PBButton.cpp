#include "game/ui/PBButton.hpp"
#include "game/scenes/PersonalBest.hpp"
#include "framework/scene_transitions.hpp"
#include <memory>

PBButton::PBButton(Game &g) : game(&g) {
  set_images(game->images.pb_button_idle, game->images.pb_button_hover,
             game->images.pb_button_click);
}

void PBButton::on_click() {
  auto in = std::make_unique<InFade>(1);
  auto out = std::make_unique<OutFade>(1);
  auto next = std::make_unique<PersonalBest>(*game);
  game->add_scene(std::move(out), std::move(next), std::move(in));
}

void PBButton::update() { Button::update(); }
void PBButton::handle_event(const sdlgame::event::Event &event) {
  Button::handle_event(event);
}
