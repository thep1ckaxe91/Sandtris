#include "game/sim/Grid.hpp"
#include "game/app/RenderConfig.hpp"
#include "game/sim/SimConfig.hpp"
#include "game/sim/TetriminoController.hpp"
#include "game/app/TetrisEvent.hpp"
#include "game/sim/tetriminoes.hpp"
#include <SDL_render.h>
#include <algorithm>
#include <bitset>
#include <cassert>
#include <queue>
#include <random>
#include <sdlgame/color.hpp>
#include <sdlgame/draw.hpp>
#include <sdlgame/math.hpp>
#include <sdlgame/random.hpp>
#include <sdlgame/rect.hpp>
#include <sdlgame/surface.hpp>

template <SDL_TextureAccess Ac> using Surface = sdlgame::surface::Surface<Ac>;
using sdlgame::color::Color;
using sdlgame::math::Vector2;
using sdlgame::rect::Rect;
using sdlgame::surface::BlendMode;
using namespace std::string_literals;

Grid::Grid(Game &game_ref)
    : m_rng(std::random_device{}()), game(game_ref),
      ghost(Surface<SDL_TEXTUREACCESS_TARGET>(32, 32)),
      sand_texture(sandtris::sim::kGridWidth, sandtris::sim::kGridHeight),
      ghost_topleft(0, -1000),
      controller(
          TetriminoController(game_ref, sandtris::random_tetrimino(m_rng))),
      ghost_color("white"), next(sandtris::random_tetrimino(m_rng)) {
  update_ghost_shape();

  set_up_boundary();

  sand_texture.set_blendmode(BlendMode::NONE);
}

void Grid::set_up_boundary() {
  for (int row = 0; row < sandtris::sim::kGridHeight + 2; row++)
    grid[row][0] = grid[row][sandtris::sim::kGridWidth + 1] =
        sandtris::Sand{sandtris::CellKind::Wall, 0};
  for (int col = 0; col < sandtris::sim::kGridWidth + 2; col++)
    grid[0][col] = grid[sandtris::sim::kGridHeight + 1][col] =
        sandtris::Sand{sandtris::CellKind::Wall, 0};
}

void Grid::handle_event(const sdlgame::event::Event &event) {
  controller.handle_event(event);
  if (event.type == sdlgame::KEYDOWN) {
    if (event["key"] == sdlgame::K_SPACE) {
      sdlgame::event::post(sandtris::to_sdl_event(sandtris::AppEvent::Slam));
      // move the tetrimino to the lowest point right below && immediatly merge
      controller.topleft = ghost_topleft;
    } else if (event["key"] == sdlgame::K_p) {
      sdlgame::event::post(
          sandtris::to_sdl_event(sandtris::AppEvent::GamePause));
      // pause scene
    } else if (event["key"] == sdlgame::K_w or event["key"] == sdlgame::K_UP) {
      update_ghost_shape();
    }
  }
}

void Grid::normalize_tetrimino() {
  // when rotate, it possible to collide with edge, in that case, we should
  // shift the position of the tetrimino
  const Rect left_barrier = sandtris::render::kLeftBarrier.to_rect();
  const Rect right_barrier = sandtris::render::kRightBarrier.to_rect();
  for (int shift = 0; shift < 16; shift++) {
    if ((controller.tetrimino.mask() >> shift) & 1U) {
      Rect tmp = Rect(
          controller.topleft +
              Vector2((3 - shift % 4) *
                          8, // FIXME: well, this is a very not honest function
                      (3 - static_cast<int>(shift / 4)) * 8),
          8, 8);
      for (int i = 0; i < 2; i++) {
        if (tmp.colliderect(left_barrier)) {
          // printf("collide left\n");
          tmp.setLeft(left_barrier.getRight());
          controller.topleft.x = tmp.getLeft() - (3 - shift % 4) * 8;
        }
      }
      for (int i = 0; i < 2; i++) {
        if (tmp.colliderect(right_barrier)) {
          // printf("collide right\n");
          tmp.setRight(right_barrier.getLeft());
          controller.topleft.x = tmp.getLeft() - (3 - shift % 4) * 8;
        }
      }
    }
  }
}

int Grid::get_score() { return score1 + score2; }

/**
 * @brief check if is scoring anything
 *
 * @param updated_sands a list of position sand that got updated
 * @return an integer represent amount of point we get
 */
int Grid::check_scoring(std::vector<GridPos> &updated_sands) {
  std::queue<GridPos> q;
  score_cells.clear();
  std::array<std::bitset<sandtris::sim::kGridWidth + 2>,
             sandtris::sim::kGridHeight + 2>
      visited;
  for (auto &[row, col] : updated_sands) {
    if (visited[row][col] == 1)
      continue;
    visited[row][col] = 1;
    std::vector<GridPos> tmp;
    sandtris::CellKind check_color = grid[row][col].kind;
    bool touchleft = false, touchright = false;
    q.push({row, col});
    while (!q.empty()) {
      GridPos u = q.front();
      tmp.push_back(u);
      q.pop();
      if (u.col == 1)
        touchleft = true;
      else if (u.col == sandtris::sim::kGridWidth)
        touchright = true;
      for (const auto &[dx, dy] : sandtris::sim::kCardinalDirs) {
        int x = dx + u.row;
        int y = dy + u.col;

        if (visited[x][y] == 0 && grid[x][y].kind == check_color) {
          q.push({static_cast<std::uint16_t>(x),
                  static_cast<std::uint16_t>(y)});
          visited[x][y] = 1;
        }
      }
    }
    if (touchleft && touchright) {
      for (GridPos v : tmp) {
        score_cells.push_back(v);
      }
    }
  }
  if (!score_cells.empty()) {
    for (auto &[i, j] : score_cells) {
      grid[i][j] = sandtris::Sand{};
    }
    sdlgame::event::post(sandtris::to_sdl_event(sandtris::AppEvent::Scoring));
  }
  return static_cast<int>(score_cells.size());
}

static std::pair<int, int> shift_to_xy(int shift) {
  return {3 - shift % 4, 3 - shift / 4};
}

void Grid::merge(std::vector<GridPos> &updated) {
  // if merge at wrong place, game over
  // a bit offset for more comfort ux
  game.m_window_draw_offset.y = 2;
  if (controller.topleft.y + 7 < 0) {
    sdlgame::event::post(sandtris::to_sdl_event(sandtris::AppEvent::GameOver));
    game.m_window_draw_offset.y = 0;
    return;
  }
  // merge
  const sandtris::CellKind merged_kind =
      sandtris::to_cell_kind(controller.tetrimino.color());
  std::uniform_int_distribution<std::uint16_t> noise_dist(0, 255);
  for (int shift = 0; shift < 16; shift++) {
    if ((controller.tetrimino.mask() >> shift) & 1U) {
      auto [x, y] = shift_to_xy(shift);
      int start_x = x * 8 + static_cast<int>(controller.topleft.x) -
                    sandtris::sim::kGridX + 1;
      int start_y = y * 8 + static_cast<int>(controller.topleft.y) -
                    sandtris::sim::kGridY + 1;

      for (int i = start_y; i < start_y + 8; i++) {
        for (int j = start_x; j < start_x + 8; j++) {
          if (i >= 1 && i <= sandtris::sim::kGridHeight && j >= 1 &&
              j <= sandtris::sim::kGridWidth) {
            updated.push_back(
                {static_cast<std::uint16_t>(i), static_cast<std::uint16_t>(j)});
            grid[i][j] = sandtris::Sand{merged_kind, static_cast<std::uint8_t>(noise_dist(m_rng))};
          }
        }
      }
    }
  }
}

void Grid::collision_check(std::vector<GridPos> &updated) {
  for (int i = 1; i <= sandtris::sim::kGridHeight + 1; i++) {
    for (int j = 1; j <= sandtris::sim::kGridWidth; j++) {
      if (grid[i][j].kind != sandtris::CellKind::Empty) {
        for (int shift = 0; shift < 16; shift++) {
          if ((controller.tetrimino.mask() >> shift) & 1U) {
            auto [x, y] = shift_to_xy(shift);
            Rect tmp = Rect(controller.topleft + Vector2(x * 8, y * 8), 8, 8);
            if (tmp.collidepoint(j + sandtris::sim::kGridX,
                                 i + sandtris::sim::kGridY - 1)) {
              Vector2 check_point(j + sandtris::sim::kGridX,
                                  i + sandtris::sim::kGridY);
              while (tmp.collidepoint(check_point)) {
                controller.topleft.y -= 1;
                tmp.move_ip(0, -1);
                int check_y = int(check_point.y - sandtris::sim::kGridY - 1);
                int check_x = int(check_point.x - sandtris::sim::kGridX);
                if (check_y >= 0 && check_y < sandtris::sim::kGridHeight + 2 &&
                    check_x >= 0 && check_x < sandtris::sim::kGridWidth + 2) {
                  if (grid[check_y][check_x].kind != sandtris::CellKind::Empty)
                    check_point.y--;
                }
              }
              merge(updated);
              controller.reset(next);
              next = sandtris::random_tetrimino(m_rng);
              sdlgame::event::post(
                  sandtris::to_sdl_event(sandtris::AppEvent::Merging));
              update_ghost_shape();
              return;
            }
          }
        }
      }
    }
  }
}

GridPos Grid::step(GridPos pos, int times) {
  int x = pos.row, y = pos.col;
  while (times--) {
    auto left = grid[x + 1][y - 1].kind != sandtris::CellKind::Empty;
    auto mid = grid[x + 1][y].kind != sandtris::CellKind::Empty;
    auto right = grid[x + 1][y + 1].kind != sandtris::CellKind::Empty;
    int d_row = !(left && mid && right);
    int d_col = mid * (left - right);
    x += d_row;
    y += d_col;
  }
  std::swap(grid[pos.row][pos.col], grid[x][y]);
  return {static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y)};
}

void Grid::update_ghost_shape() {
  auto get_from_pos = [&](const int i, const int j) {
    return (3 - i) * 4 + (3 - j);
  };
  ghost.fill(Color{"none"});
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if ((controller.tetrimino.mask() >> get_from_pos(i, j)) & 1U) {
        sdlgame::draw::rect(ghost, ghost_color, Rect(j * 8, i * 8, 8, 8), 1);
      }
    }
  }
}

void Grid::update_ghost() {
  std::bitset<4> checked;      // if the i-th column is checked or not
  int min_drop_distance = 144; // min vertical distance the ghost can fall

  const int controller_x = static_cast<int>(controller.topleft.x),
            controller_y = static_cast<int>(controller.topleft.y);

  for (int shift = 0; shift < 16; shift++) {
    if (((controller.tetrimino.mask() >> shift) & 1U) && !checked[shift % 4]) {
      checked[shift % 4] = 1;
      const auto [x, y] = shift_to_xy(shift);
      const int left =
          static_cast<int>(controller_x) + 8 * x - sandtris::sim::kGridX;
      const int right = left + 8;

      for (int j = left; j < right; j++) {
        int i = controller_y + 8 * y - sandtris::sim::kGridY;
        int cnt = 0;
        while (i < sandtris::sim::kGridHeight + 1 &&
               grid[i++][j + 1].kind == sandtris::CellKind::Empty) {
          if (++cnt >= min_drop_distance)
            break;
        }
        min_drop_distance = std::min(min_drop_distance, cnt);
      }
    }
  }

  ghost_topleft =
      Vector2(controller_x, controller_y + min_drop_distance - 8 - 1);
}

void Grid::update() {
  update_timer += game.m_clock.delta_time().count();
  if (update_timer >= fixed_delta_time) {
    std::vector<GridPos> updated_sands;
    update_timer -= fixed_delta_time;

    for (int row = sandtris::sim::kGridHeight; row >= 1; row--) {
      for (int col = 1; col <= sandtris::sim::kGridWidth; col++) {
        if (grid[row][col].kind != sandtris::CellKind::Empty) {
          int step_times = sdlgame::random::randint(
              1, sandtris::sim::kDefaultPhysics.max_step_range);
          GridPos new_pos = step(
              {static_cast<std::uint16_t>(row), static_cast<std::uint16_t>(col)},
              step_times);
          if (row != new_pos.row || col != new_pos.col)
            updated_sands.push_back(new_pos);
        }
      }
    }
    collision_check(updated_sands);
    if (!updated_sands.empty()) {
      int added = check_scoring(updated_sands);
      if (added > 0) {
        int split = sdlgame::random::randint(2, added - 2);
        score1 += split;
        score2 += added - split;
      }
    }
  }
  if (game.m_window_draw_offset.y != 0)
    game.m_window_draw_offset.y--;
  controller.update();
  normalize_tetrimino();
  update_ghost();
}

void Grid::draw_ghost() { game.m_window.blit(ghost, ghost_topleft); }

void Grid::draw() {
  sand_texture.lock();

  auto [raw_pixels, pitch] = sand_texture.get_lock();

  auto *pixels = reinterpret_cast<uint32_t *>(raw_pixels);
  int width_in_pixels = pitch / 4;

  for (int row = 1; row <= sandtris::sim::kGridHeight; row++) {
    int row_offset = (row - 1) * width_in_pixels;
    for (int col = 1; col <= sandtris::sim::kGridWidth; col++) {
      if (grid[row][col].kind == sandtris::CellKind::Empty) {
        pixels[row_offset + (col - 1)] = 0xff000000;
        continue;
      }
      Color c = sandtris::render::color_for(grid[row][col].kind) +
                Color{uint8_t(grid[row][col].color_offset_rgb >> 4 & 15),
                      uint8_t(grid[row][col].color_offset_rgb >> 2 & 15),
                      uint8_t(grid[row][col].color_offset_rgb & 15)};

      uint32_t pixel_color = (255U << 24) | (c.r << 16) | (c.g << 8) | c.b;
      pixels[row_offset + (col - 1)] = pixel_color;
    }
  }

  sand_texture.unlock();

  game.m_window.blit(sand_texture,
                     {sandtris::sim::kGridX, sandtris::sim::kGridY});

  controller.draw();
  draw_ghost();
}
