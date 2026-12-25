#include "game/scenes/GamePlay.hpp"
#include "game/app/Assets.hpp"
#include "framework/Game.hpp"
#include "game/scenes/GameOver.hpp"
#include "game/sim/Grid.hpp"
#include "game/ui/PauseButton.hpp"
#include "game/app/RenderConfig.hpp"
#include "game/app/TetrisEvent.hpp"
#include "framework/scene_transitions.hpp"
#include <SDL_render.h>
#include <iostream>
#include <memory>
#include <sdlgame/color.hpp>
#include <sdlgame/draw.hpp>
#include <sdlgame/font.hpp>
#include <sdlgame/math.hpp>
#include <sdlgame/music.hpp>
#include <sdlgame/rect.hpp>
#include <sdlgame/surface.hpp>

using sdlgame::color::Color;
using sdlgame::math::Vector2;
using sdlgame::rect::Rect;
using sdlgame::surface::Surface;

namespace {
constexpr Vector2 kScoreDisplayCenter{132, 123};
constexpr sandtris::render::RectSpec kNextShapeDisplayArea{116, 25, 32, 31};
constexpr sandtris::render::RectSpec kNextShapeDisplayRect{120, 28, 24, 24};
constexpr sandtris::render::RectSpec kNextColorDisplayRect{129, 71, 7, 23};
constexpr sandtris::render::RectSpec kCountDownDisplayRect{32, 51, 48, 16};
constexpr double kGameplayBgSpeed = 10.0;
} // namespace

GamePlay::GamePlay(Game &game_ref)
    : Scene(game_ref), m_grid(game_ref), m_blipcount(100), m_gameover(false),
      m_pausing(false) {

  m_score_surf = game.assets.main_font.render(
      "0", sdlgame::font::AntiAlias::SOLID, Color{"white"});
  m_score_rect = m_score_surf.get_rect();
  m_score_rect.setCenter(kScoreDisplayCenter);

  m_next_display_color = m_grid.next.color();
  const Rect next_color_rect = kNextColorDisplayRect.to_rect();
  m_flow1 = next_color_rect.inflate(0, 5);
  m_flow2 = m_flow1.move(0, next_color_rect.getHeight());

  m_next_shape_surf = Surface<SDL_TEXTUREACCESS_TARGET>(
      kNextShapeDisplayRect.w, kNextShapeDisplayRect.h);
  redraw_next_shape();

  m_change_shape = std::make_shared<Animation>(game, 120);
  m_change_shape->load(game.assets.root /
                       sandtris::assets::kChangeNextShapeDir);
  auto tmp = Surface<SDL_TEXTUREACCESS_TARGET>(kNextShapeDisplayArea.w,
                                               kNextShapeDisplayArea.h);
  tmp.fill(Color{0, 0, 0, 0});
  m_change_shape->set_default_image(
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
          tmp.copy<SDL_TEXTUREACCESS_STATIC>()));

  m_count_down = std::make_shared<Animation>(game, 1);
  m_count_down->load(game.assets.root / sandtris::assets::kCountDownDir);
  tmp = Surface<SDL_TEXTUREACCESS_TARGET>(kCountDownDisplayRect.w,
                                          kCountDownDisplayRect.h);
  tmp.fill(Color{0, 0, 0, 0});
  m_count_down->set_default_image(
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
          tmp.copy<SDL_TEXTUREACCESS_STATIC>()));
  m_count_down->play();

  sdlgame::music::load(game.assets.root / sandtris::assets::kGamePlayMusic);
  sdlgame::music::play(-1, 2000);

  m_pause_button = std::make_shared<PauseButton>(game);
  m_pause_button->get_rect().setTopRight(sandtris::render::kResolutionWidth, 0);
}

void GamePlay::load_grid(Grid /*grid*/) {
  std::cerr << "Load grid have not yet implemented properly\n";
}

void GamePlay::redraw_next_shape() {
  m_next_shape_surf.fill(Color{});
  const bool offset = m_grid.next.type() != sandtris::TetriminoType::I &&
                      m_grid.next.type() != sandtris::TetriminoType::O;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if ((m_grid.next.mask() >> (15 - i * 4 - j)) & 1U) {
        sdlgame::draw::rect(
            m_next_shape_surf, Color("white"),
            Rect(Vector2(6 * j, 6 * i) + (offset ? Vector2(4, 1) : Vector2()),
                 6, 6));
      }
    }
  }
}

void GamePlay::handle_event(const sdlgame::event::Event &event) {
  using sandtris::AppEvent;
  using sandtris::to_sdl_event;
  if (!m_count_down->is_playing()) {
    m_grid.handle_event(event);
    m_pause_button->handle_event(event);
  }
  if (event.type == to_sdl_event(AppEvent::Scoring)) {
    m_score_surf = game.assets.main_font.render(
        std::to_string(m_grid.get_score()), sdlgame::font::AntiAlias::SOLID,
        Color{"white"});
    m_score_rect = m_score_surf.get_rect();
    m_score_rect.setCenter(kScoreDisplayCenter);
    if (game.save_store.get_personal_best() < m_grid.get_score())
      game.save_store.set_personal_best(m_grid.get_score());
  } else if (event.type == to_sdl_event(AppEvent::Merging)) {
    m_next_display_color = m_grid.next.color();
    redraw_next_shape();
    m_change_shape->play();
  } else if (event.type == to_sdl_event(AppEvent::GameOver)) {
    sdlgame::music::stop();
    game.save_store.delete_grid_data();
    m_gameover = true;
  } else if (event.type == to_sdl_event(AppEvent::ButtonClick)) {
    sdlgame::music::pause();
    m_pausing = true;
    game.save_store.save_grid_data(m_grid);
  } else if (event.type == sdlgame::KEYDOWN) {
    if ((event["key"] == sdlgame::K_p or event["key"] == sdlgame::K_ESCAPE) and
        !game.in_transitioning() && !game.out_transitioning() and !m_gameover) {
      m_pause_button->on_click();
      sdlgame::music::pause();
      m_pausing = true;
      game.save_store.save_grid_data(m_grid);
    }
  }
}

void GamePlay::update() {
  using sandtris::AppEvent;
  using sandtris::to_sdl_event;
  if (m_pausing && is_working() and
      !(game.out_transitioning() or game.in_transitioning())) {
    m_pausing = false;
    m_count_down->reset();
    m_count_down->play();
  }
  if (!m_gameover) {
    if (!m_count_down->is_playing() && !m_pausing) {
      sdlgame::music::resume();
      m_grid.update();
      double delta_y = -s_flow_speed * game.m_clock.delta_time().count();
      m_flow1.move_ip(0, delta_y);
      m_flow2.move_ip(0, delta_y);
      const Rect next_color_rect = kNextColorDisplayRect.to_rect();
      if (m_flow1.getBottom() - 1 <= next_color_rect.getTop()) {
        m_flow1.setTop(m_flow2.getBottom());
        m_color_flow1 = sandtris::render::color_for(m_next_display_color);
      }
      if (m_flow2.getBottom() - 1 <= next_color_rect.getTop()) {
        m_flow2.setTop(m_flow1.getBottom());
        m_color_flow2 = sandtris::render::color_for(m_next_display_color);
      }
      m_change_shape->update();
    } else {
      if (m_count_down->frame_changed()) {
        if (m_count_down->get_frame_index() != 4)
          sdlgame::event::post(to_sdl_event(AppEvent::CountDown));
        else
          sdlgame::event::post(to_sdl_event(AppEvent::CountDownStart));
      }
      m_count_down->update();
    }
    m_bg_offset.x -= kGameplayBgSpeed * game.m_clock.delta_time().count();
    m_bg_offset.y -= kGameplayBgSpeed * game.m_clock.delta_time().count();
    if (m_bg_offset.x <= -8)
      m_bg_offset = Vector2();
    m_pause_button->update();
  } else {
    m_blipcount--;
  }
}

void GamePlay::draw() {
  game.m_window.blit(*game.images.gameplay_background, m_bg_offset);

  const Rect next_color_rect = kNextColorDisplayRect.to_rect();
  sdlgame::draw::rect(game.m_window, m_color_flow1,
                      m_flow1.overlap(next_color_rect));
  sdlgame::draw::rect(game.m_window, m_color_flow2,
                      m_flow2.overlap(next_color_rect));

  game.m_window.blit(*game.images.game_frame, Vector2());

  game.m_window.blit(m_next_shape_surf,
                     Vector2(kNextShapeDisplayRect.x, kNextShapeDisplayRect.y));

  game.m_window.blit(m_change_shape->get_image(),
                     Vector2(kNextShapeDisplayArea.x, kNextShapeDisplayArea.y));
  if (!(m_blipcount / 10 & 1) && m_blipcount >= 0)
    m_grid.draw();

  if (m_count_down->is_playing())
    game.m_window.blit(m_count_down->get_image(),
                       Vector2(kCountDownDisplayRect.x, kCountDownDisplayRect.y));

  if (m_blipcount == -1) {
    auto out = std::make_unique<OutSwipeDown>();
    auto in = std::make_unique<InSwipeDown>();
    std::unique_ptr<Scene> next =
        std::make_unique<GameOver>(game, m_grid.get_score());
    game.pop_scene(std::move(out), std::move(next), std::move(in));
  }

  game.m_window.blit(m_pause_button->get_image(),
                     m_pause_button->get_rect().getTopLeft());
  game.m_window.blit(m_score_surf, m_score_rect.getTopLeft());
}

GamePlay::~GamePlay() {}
