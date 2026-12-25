#include "game/sim/TetriminoController.hpp"
#include "game/app/RenderConfig.hpp"
#include "game/sim/Sand.hpp"
#include "game/sim/SimConfig.hpp"
#include <sdlgame/color.hpp>
#include <sdlgame/constants.hpp>
#include <sdlgame/draw.hpp>
#include <sdlgame/key.hpp>
#include <sdlgame/rect.hpp>

using Color = sdlgame::color::Color;
using Rect = sdlgame::rect::Rect;

TetriminoController::TetriminoController(Game &g, sandtris::Tetrimino t)
    : game(g), draw_surf(sandtris::sim::kTetriminoEdge,
                         sandtris::sim::kTetriminoEdge),
      topleft(sandtris::render::kSpawnPos), tetrimino(t) {
  redraw();
}

void TetriminoController::reset(sandtris::Tetrimino t) {
  tetrimino = t;
  topleft = sandtris::render::kSpawnPos;
  redraw();
}

void TetriminoController::draw() { game.m_window.blit(draw_surf, topleft); }

void TetriminoController::update() {
  auto keys = sdlgame::key::get_pressed();
  const auto &phys = sandtris::sim::kDefaultPhysics;
  topleft.x += ((keys[sdlgame::K_d] or keys[sdlgame::K_RIGHT]) -
                (keys[sdlgame::K_a] or keys[sdlgame::K_LEFT])) *
               phys.sideway_move_speed_pps * game.m_clock.delta_time().count();
  topleft.y +=
      game.m_clock.delta_time().count() *
      (keys[sdlgame::K_s] or keys[sdlgame::K_DOWN] ? phys.fast_fall_speed_pps
                                                   : phys.fall_speed_pps);
}

void TetriminoController::rotate() {
  tetrimino.rotate_cw();
  redraw();
}

void TetriminoController::redraw() {
  draw_surf.fill(Color());
  const Color piece_color = sandtris::render::color_for(tetrimino.color());
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      if ((tetrimino.mask() >> (15 - i * 4 - j)) & 1U)
        sdlgame::draw::rect(draw_surf, piece_color, Rect(8 * j, 8 * i, 8, 8));
}

void TetriminoController::handle_event(const sdlgame::event::Event &event) {
  if (event.type == sdlgame::KEYDOWN) {
    if (event["key"] == sdlgame::K_UP or event["key"] == sdlgame::K_w)
      rotate();
  }
}
