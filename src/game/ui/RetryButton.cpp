#include "game/ui/RetryButton.hpp"
#include "game/scenes/GamePlay.hpp"
#include "game/app/SaveData.hpp"
#include "framework/scene_transitions.hpp"
#include <memory>

RetryButton::RetryButton(Game &g) : game(&g) {
  set_images(game->images.retry_button_idle, game->images.retry_button_hover,
             game->images.retry_button_click);
}

void RetryButton::handle_event(const sdlgame::event::Event &event) {
  Button::handle_event(event);
}
void RetryButton::on_click() {
  auto out = std::make_unique<OutSwipeDown>();
  auto in = std::make_unique<InSwipeDown>();
  auto next = std::make_unique<GamePlay>(*game);
  game->save_store.delete_grid_data();
  game->clear_scene(std::move(out), std::move(next), std::move(in));
}
void RetryButton::update() { Button::update(); }
