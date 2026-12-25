#pragma once
#ifndef TETRIMINO_CONTROLLER_HPP
#define TETRIMINO_CONTROLLER_HPP
#include "framework/Game.hpp"
#include "game/sim/Tetrimino.hpp"
#include <sdlgame/event.hpp>
#include <sdlgame/surface.hpp>
/**
 *
 * The controller IS NOT RESPONSIBLE to check if the tetrimino is collide with
 * any Sand yet, that's the grid responsible for that this also responsible for
 * drawing and controlling the tetrimino movement and rotation. The grid should have
 * a properties of type TetriminoController
 */
class TetriminoController {
public:
  Game &game;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_TARGET> draw_surf;
  sdlgame::math::Vector2 topleft;
  sandtris::Tetrimino tetrimino;
  TetriminoController(Game &game, sandtris::Tetrimino tetrimino);

  // deleted default constructor because of Game&
  TetriminoController() = delete;

  void reset(sandtris::Tetrimino tetrimino);
  void draw();
  void redraw();
  void update();
  void rotate();
  void handle_event(const sdlgame::event::Event &event);
};

#endif
