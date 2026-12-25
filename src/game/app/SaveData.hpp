#pragma once
#ifndef SAVEDATA_HPP
#define SAVEDATA_HPP

#include <filesystem>
#include <utility>

class Grid;

class SaveStore {
  std::filesystem::path m_save_dir;

public:
  SaveStore() = default;
  explicit SaveStore(std::filesystem::path save_dir);

  int get_personal_best() const;
  void set_personal_best(int score);

  float get_sfx_volume();
  float get_music_volume();
  void set_sfx_volume(float value);
  void set_music_volume(float value);

  // check if there's on going Gameplay
  bool have_grid_data() const;
  bool delete_grid_data();
  bool save_grid_data(Grid &grid);
  void load_grid_data(Grid &grid);

  bool save_window_info(int x, int y, int width, int height);
  std::pair<std::pair<int, int>, std::pair<int, int>> load_window_info() const;
};

#endif
