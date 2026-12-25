#include "game/app/Assets.hpp"
#include "game/app/RenderConfig.hpp"
#include <utility>

Assets::Assets(std::filesystem::path asset_root)
    : root(std::move(asset_root)),
      main_font(root / sandtris::assets::kMainFont, sandtris::render::kFontSize) {
  images.load(root);
  sfx.load(root);
}
