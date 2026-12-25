#pragma once
#ifndef GRID_HPP
#define GRID_HPP
#include "framework/Game.hpp"
#include "game/sim/Sand.hpp"
#include "game/sim/SimConfig.hpp"
#include "game/sim/Tetrimino.hpp"
#include "game/sim/TetriminoController.hpp"
#include <array>
#include <cstdint>
#include <random>
#include <sdlgame/surface.hpp>
#include <type_traits>
#include <vector>

/**
 * Yes, the array start from 1, the rest is the border
 */

struct GridPos {
  std::uint16_t row = 0;
  std::uint16_t col = 0;

  constexpr bool operator==(const GridPos &) const = default;
};
static_assert(std::is_trivially_copyable_v<GridPos>);

class Grid {
private:
  const double fixed_delta_time = 0.05;
  double update_timer = 0; // erm, rather use struct
  std::mt19937 m_rng;

public:
  Game &game;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_TARGET> ghost;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_STREAMING> sand_texture;
  sdlgame::math::Vector2 ghost_topleft;
  std::vector<GridPos> score_cells;
  TetriminoController controller;
  sdlgame::color::Color ghost_color;

  sandtris::Tetrimino next;
  int score1 = 0, score2 = 0;

  std::array<std::array<sandtris::Sand, sandtris::sim::kGridWidth + 2>,
             sandtris::sim::kGridHeight + 2>
      grid{};

  Grid(Game &game);
  Grid(Game &game,
       const std::array<
           std::array<sandtris::Sand, sandtris::sim::kGridWidth + 2>,
           sandtris::sim::kGridHeight + 2> &grid,
       const sandtris::Tetrimino &next, const TetriminoController &controller);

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
