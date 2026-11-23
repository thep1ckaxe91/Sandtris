#pragma once
#ifndef GRID_HPP
#define GRID_HPP
#include "Game.hpp"
#include "Sand.hpp"
#include "Tetrimino.hpp"
#include "TetriminoController.hpp"
#include "config.hpp"
#include <sdlgame/surface.hpp>

/**
 * Yes, the array start from 1, the rest is the border
 */

struct GridPos {
  std::uint8_t row;
  std::uint8_t col;

  GridPos(std::uint8_t _row, std::uint8_t _col) : row(_row), col(_col) {}
  constexpr bool operator==(const GridPos &) const = default;
};

class Grid {
private:
  const double fixed_delta_time = 0.05;
  double update_timer = 0; // erm, rather use struct
public:
  Game &game;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_TARGET> ghost;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_STREAMING> sand_texture;
  sdlgame::math::Vector2 ghost_topleft;
  std::vector<GridPos> score_cells;
  TetriminoController controller;
  sdlgame::color::Color ghost_color;

  Tetrimino next;
  int score1 = 0, score2 = 0;

  std::array<std::array<Sand, sandtris::cfg::GRID_WIDTH + 2>,
             sandtris::cfg::GRID_HEIGHT + 2>
      grid{};

  Grid(Game &game);
  Grid(Game &game,
       const std::array<std::array<Sand, sandtris::cfg::GRID_WIDTH + 2>,
                        sandtris::cfg::GRID_HEIGHT + 2> &grid,
       const Tetrimino &next, const TetriminoController &controller);

  // TODO: maybe we should still allow moving && copying? or just create a
  // constructor that allow restore state
  Grid(const Grid &) = delete;
  Grid(Grid &&) = delete;
  void operator=(const Grid &) = delete;
  void operator=(Grid &&) = delete;

  int get_score();

  void update();
  void draw();
  void handle_event(const sdlgame::event::Event &event);

private:
  void normalize_tetrimino();

  void collision_check(std::vector<GridPos> &updated);
  void merge(std::vector<GridPos> &updated_sands);

  int check_scoring(std::vector<GridPos> &updated_sands);

  void update_ghost();
  void update_ghost_shape();
  void draw_ghost();
  GridPos step(GridPos, int);
  void set_up_boundary();
};

#endif
