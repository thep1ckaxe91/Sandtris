#include "game/app/Sandtris.hpp"
#include "sdlgame/engine.hpp"
#include "sdlgame/mixer.hpp"
#include <filesystem>

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
  sdlgame::init();
  sdlgame::mixer::init();
  sdlgame::mixer::set_num_channels(16);

  const std::filesystem::path asset_root = sdlgame::get_base_path() / "assets";

  Sandtris game(asset_root);
  game.run();

  return 0;
}
