#include "game/scenes/GameOver.hpp"
#include "framework/Scene.hpp"
#include <sdlgame/color.hpp>
#include <sdlgame/font.hpp>
#include <sdlgame/math.hpp>

using sdlgame::color::Color;
using sdlgame::math::Vector2;

namespace {
constexpr Vector2 kMenuButtonPos{39, 97};
constexpr Vector2 kRetryButtonPos{91, 97};
constexpr Vector2 kMidBottomNewScore{80, 42};
constexpr Vector2 kMidBottomPb{80, 77};
} // namespace

GameOver::GameOver(Game &game_ref, int score)
    : Scene(game_ref), new_score(score) {
  menu = std::make_shared<MenuButton>(game);
  menu->get_rect().setTopLeft(kMenuButtonPos);

  retry = std::make_shared<RetryButton>(game);
  retry->get_rect().setTopLeft(kRetryButtonPos);

  pb = game.save_store.get_personal_best();

  if (new_score > pb) {
    game.save_store.set_personal_best(new_score);
    pb_surf = game.assets.main_font.render(
        "NEW PB !", sdlgame::font::AntiAlias::SOLID, Color{"white"});
  } else {
    pb_surf = game.assets.main_font.render(
        std::to_string(pb), sdlgame::font::AntiAlias::SOLID, Color{"white"});
  }

  new_score_surf = game.assets.main_font.render(
      std::to_string(new_score), sdlgame::font::AntiAlias::SOLID,
      Color{"white"});
  new_score_rect = new_score_surf.get_rect();
  new_score_rect.setMidBottom(kMidBottomNewScore);
  pb_rect = pb_surf.get_rect();
  pb_rect.setMidBottom(kMidBottomPb);
}

void GameOver::handle_event(const sdlgame::event::Event &event) {
  menu->handle_event(event);
  retry->handle_event(event);
}

void GameOver::update() {
  menu->update();
  retry->update();
}

void GameOver::draw() {
  game.m_window.blit(*game.images.gameover_screen, Vector2());
  game.m_window.blit(menu->get_image(), menu->get_rect().getTopLeft());
  game.m_window.blit(retry->get_image(), retry->get_rect().getTopLeft());

  game.m_window.blit(new_score_surf, new_score_rect.getTopLeft());
  game.m_window.blit(pb_surf, pb_rect.getTopLeft());
}
