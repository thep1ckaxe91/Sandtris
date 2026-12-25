#include "game/app/Images.hpp"
#include <SDL_render.h>
#include <sdlgame/engine.hpp>
#include <sdlgame/image.hpp>
#include <sdlgame/surface.hpp>

template <SDL_TextureAccess Ac> using Surface = sdlgame::surface::Surface<Ac>;

Images::Images() = default;
void Images::load(const std::filesystem::path &asset_root) {

  const std::filesystem::path base_path = asset_root / "image";
  start_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "start_button" / "start_button_idle.png"));
  start_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "start_button" / "start_button_hover.png"));
  start_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "start_button" / "start_button_click.png"));

  credit_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "credit_button" / "credit_button_idle.png"));
  credit_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "credit_button" / "credit_button_hover.png"));
  credit_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "credit_button" / "credit_button_click.png"));

  quit_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "quit_button" / "quit_button_idle.png"));
  quit_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "quit_button" / "quit_button_hover.png"));
  quit_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "quit_button" / "quit_button_click.png"));

  back_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "back_button" / "back_button_idle.png"));
  back_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "back_button" / "back_button_hover.png"));
  back_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "back_button" / "back_button_click.png"));

  menu_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "menu_button" / "menu_button_idle.png"));
  menu_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "menu_button" / "menu_button_hover.png"));
  menu_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "menu_button" / "menu_button_click.png"));

  retry_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "retry_button" / "retry_button_idle.png"));
  retry_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "retry_button" / "retry_button_hover.png"));
  retry_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "retry_button" / "retry_button_click.png"));

  pb_button_idle = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "ui" / "personal_best" / "pb_idle.png"));
  pb_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "personal_best" / "pb_hover.png"));
  pb_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "personal_best" / "pb_click.png"));

  htp_button_idle = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "ui" / "how_to_play" / "htp_idle.png"));
  htp_button_hover = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "ui" / "how_to_play" / "htp_hover.png"));
  htp_button_click = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "ui" / "how_to_play" / "htp_click.png"));

  pause_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "pause_button" / "pause_button_idle.png"));
  pause_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "pause_button" / "pause_button_hover.png"));
  pause_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "pause_button" / "pause_button_click.png"));

  option_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "option_button" / "option_button_idle.png"));
  option_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "option_button" / "option_button_hover.png"));
  option_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "option_button" / "option_button_click.png"));

  resume_button_idle =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "resume_button" / "resume_idle.png"));
  resume_button_hover =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "resume_button" / "resume_hover.png"));
  resume_button_click =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "ui" / "resume_button" / "resume_click.png"));

  gameplay_background =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "background" / "gameplay_background.png"));
  mainmenu_background =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "background" / "mainmenu_sand_background.png"));
  credit_image = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "background" / "credit_image.png"));
  game_frame = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "background" / "game_frame.png"));
  instruction_image = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "background" / "instruction.png"));
  pb_background =
      std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(sdlgame::image::load(
          base_path / "background" / "view_personal_best.png"));
  pause_background = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "background" / "pause_background.png"));
  gameover_screen = std::make_shared<Surface<SDL_TEXTUREACCESS_STATIC>>(
      sdlgame::image::load(base_path / "background" / "gameover_screen.png"));
}
