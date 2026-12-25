#include "game/app/SaveData.hpp"
#include "game/sim/Grid.hpp"
#include "game/sim/SimConfig.hpp"
#include <cstring>
#include <fstream>
#include <iostream>
#include <utility>

namespace {
namespace fs = std::filesystem;

int bytes_to_int(const char *c) {
  int val;
  std::memcpy(&val, c, sizeof(int));
  return val;
}

double bytes_to_double(const char *c) {
  double val;
  std::memcpy(&val, c, sizeof(double));
  return val;
}
} // namespace

SaveStore::SaveStore(std::filesystem::path save_dir)
    : m_save_dir(std::move(save_dir)) {}

int SaveStore::get_personal_best() const {
  return 0; // Stub for now
}

void SaveStore::set_personal_best(int /*score*/) {
  // Stub for now
}

float SaveStore::get_sfx_volume() {
  const fs::path path = m_save_dir / "sfx_volume.sandtris";
  if (!fs::exists(path)) {
    set_sfx_volume(1.0f);
    return 1.0f;
  }
  std::ifstream file{path};
  float res = 1.0f;
  try {
    file >> res;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
  }
  return res;
}

float SaveStore::get_music_volume() {
  const fs::path path = m_save_dir / "music_volume.sandtris";
  if (!fs::exists(path)) {
    set_music_volume(1.0f);
    return 1.0f;
  }
  std::ifstream file{path};
  float res = 1.0f;
  try {
    file >> res;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
  }
  return res;
}

void SaveStore::set_sfx_volume(float value) {
  std::ofstream file(m_save_dir / "sfx_volume.sandtris");
  file << (value < 0 ? 0 : (value > 1 ? 1 : value));
}

void SaveStore::set_music_volume(float value) {
  std::ofstream file(m_save_dir / "music_volume.sandtris");
  file << (value < 0 ? 0 : (value > 1 ? 1 : value));
}

bool SaveStore::have_grid_data() const {
  return fs::exists(m_save_dir / "grid.sandtris");
}

bool SaveStore::delete_grid_data() {
  try {
    return fs::remove(m_save_dir / "grid.sandtris");
  } catch (const fs::filesystem_error &e) {
    std::cerr << "Error deleting file: " << e.what() << std::endl;
    return false;
  }
}

bool SaveStore::save_grid_data(Grid & /*grid*/) {
  return false; // Stub for now
}

void SaveStore::load_grid_data(Grid &grid) {
  std::ifstream file(m_save_dir / "grid.sandtris", std::ios_base::binary);
  if (!file.is_open())
    return;

  char tmp[8];
  std::uint8_t tmp_byte = 0;
  std::uint8_t tmp_byte2 = 0;

  file.read(tmp, 8);
  grid.controller.topleft.x = bytes_to_double(tmp);
  file.read(tmp, 8);
  grid.controller.topleft.y = bytes_to_double(tmp);

  file.read(reinterpret_cast<char *>(&tmp_byte), 1);  // color
  file.read(reinterpret_cast<char *>(&tmp_byte2), 1); // type
  auto cur_type =
      sandtris::parse_tetrimino_type(tmp_byte2).value_or(sandtris::TetriminoType::I);
  auto cur_color =
      sandtris::parse_sand_color(tmp_byte).value_or(sandtris::SandColor::Red);
  sandtris::Tetrimino cur_tetrimino(cur_type, cur_color);
  file.read(reinterpret_cast<char *>(&tmp_byte), 1);
  cur_tetrimino.set_rotation(tmp_byte);
  grid.controller.tetrimino = cur_tetrimino;
  grid.controller.redraw();

  file.read(reinterpret_cast<char *>(&tmp_byte), 1);  // type
  file.read(reinterpret_cast<char *>(&tmp_byte2), 1); // color
  auto next_type =
      sandtris::parse_tetrimino_type(tmp_byte).value_or(sandtris::TetriminoType::I);
  auto next_color =
      sandtris::parse_sand_color(tmp_byte2).value_or(sandtris::SandColor::Red);
  grid.next = sandtris::Tetrimino(next_type, next_color);

  file.read(tmp, 4);
  int total_score = bytes_to_int(tmp);
  if (total_score != 0) {
    grid.score2 = total_score / 2;
    grid.score1 = total_score - grid.score2;
  }

  for (int i = 0; i < sandtris::sim::kGridHeight; i++) {
    for (int j = 0; j < sandtris::sim::kGridWidth; j++) {
      file.read(reinterpret_cast<char *>(&tmp_byte), 1);
      grid.grid[i + 1][j + 1].kind =
          sandtris::parse_cell_kind(tmp_byte).value_or(sandtris::CellKind::Empty);
    }
  }
  for (int i = 0; i < sandtris::sim::kGridHeight; i++) {
    for (int j = 0; j < sandtris::sim::kGridWidth; j++) {
      file.read(reinterpret_cast<char *>(&tmp_byte), 1);
      grid.grid[i + 1][j + 1].color_offset_rgb = tmp_byte;
    }
  }
}

bool SaveStore::save_window_info(int x, int y, int width, int height) {
  std::ofstream file(m_save_dir / "resolution.sandtris");
  try {
    file << x << " " << y << " " << width << " " << height;
  } catch (const std::exception &e) {
    std::cerr << "Cant save info" << std::endl;
    return false;
  }
  if (file.bad() or file.fail()) {
    return false;
  }
  return true;
}

std::pair<std::pair<int, int>, std::pair<int, int>>
SaveStore::load_window_info() const {
  std::pair<std::pair<int, int>, std::pair<int, int>> res = {{0, 0}, {0, 0}};
  try {
    std::ifstream file(m_save_dir / "resolution.sandtris");
    if (file.is_open()) {
      file >> res.first.first >> res.first.second >> res.second.first >>
          res.second.second;
      if (res.second.first == 0 or res.second.second == 0)
        return {{0, 0}, {0, 0}};
    }
  } catch (const std::exception &e) {
    std::cerr << "Cant load info\n" << std::endl;
    return {{0, 0}, {0, 0}};
  }
  return res;
}
