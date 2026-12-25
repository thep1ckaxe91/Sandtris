#pragma once
#ifndef SANDTRIS_HPP
#define SANDTRIS_HPP

#include "framework/Game.hpp"
#include <filesystem>

class Sandtris : public Game {
  bool played = false;

public:
  explicit Sandtris(const std::filesystem::path &asset_root);

  void update() override;
  void draw() override;
  void run() override;
};

#endif
