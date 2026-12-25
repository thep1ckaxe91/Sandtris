#include "game/ui/ResumeButton.hpp"
#include "game/scenes/GamePlay.hpp"
#include "game/app/SaveData.hpp"
#include "framework/scene_transitions.hpp"

ResumeButton::ResumeButton(Game &g) : game(&g) {
  set_images(game->images.resume_button_idle, game->images.resume_button_hover,
             game->images.resume_button_click);
}

void ResumeButton::update() { Button::update(); }
void ResumeButton::handle_event(const sdlgame::event::Event &event) {
  Button::handle_event(event);
}
void ResumeButton::on_click() {
  auto out = std::make_unique<OutSwipeDown>(1);
  auto in = std::make_unique<InSwipeDown>(1);
  auto next = std::make_unique<GamePlay>(*game);
  // next->load_grid(load_grid_data(game));
  game->pop_scene(std::move(out), std::move(next), std::move(in));
}
