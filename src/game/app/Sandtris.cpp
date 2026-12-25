#include "game/app/Sandtris.hpp"
#include "game/app/Assets.hpp"
#include "game/app/RenderConfig.hpp"
#include "framework/scene_transitions.hpp"
#include "game/scenes/splash_screens.hpp"
#include <SDL2/SDL_render.h>
#include <memory>
#include <print>
#include <sdlgame/color.hpp>
#include <sdlgame/constants.hpp>
#include <sdlgame/display.hpp>
#include <sdlgame/engine.hpp>
#include <sdlgame/math.hpp>
#include <sdlgame/surface.hpp>

using namespace std::string_literals;

using sdlgame::color::Color;
using sdlgame::math::Vector2;
using sdlgame::surface::Surface;
using Timer = sdlgame::time::Timer;
using TimerManager = sdlgame::time::TimerManager;

static void print_bench_stat() {
  for (auto &[name, stat] : TimerManager::instance().get_all()) {
    std::print("{} stats:\nTotal: {}\nMax: {}\nMin: {}\nAvg: {}\n", name,
               stat.total_time.count(), stat.max_time.count(),
               stat.min_time.count(), stat.avg_time().count());
  }
}

Sandtris::Sandtris(const std::filesystem::path &asset_root)
    : Game(sdlgame::display::set_mode(
               sandtris::render::kResolutionWidth,
               sandtris::render::kResolutionHeight,
               0 | sdlgame::MAXIMIZED | sdlgame::RESIZABLE),
           asset_root) {

  m_window = Surface<SDL_TEXTUREACCESS_TARGET>(
      sandtris::render::kResolutionWidth, sandtris::render::kResolutionHeight);
  sdlgame::display::get_window_size(); // TODO: this is intended to assign
                                       // proxy_surf a value it suppose to be,
                                       // but there should be a way to make
                                       // this unnecessary
  // comment this so that i get a free fps view at the caption
  // auto res = save_store.load_window_info();
  // if (res.second.first == 0)
  //     sdlgame::display::fullscreen_desktop();
  // else
  // {
  // sdlgame::display::set_window_size(res.second.first, res.second.second);
  // sdlgame::display::set_window_pos(res.first.first, res.first.second);
  // }
  sdlgame::display::set_caption("Sandtris - Made by thep1ckaxe");
  sdlgame::display::set_icon(
      (assets.root / sandtris::assets::kIcon).c_str());
}

void Sandtris::update() {
  Timer t("update");
  if (!m_scene_list.empty())
    if (m_scene_list.back()) {
      m_scene_list.back()->update();
    }

  // FIXME: This could be refactor to a state machine for readability and also
  // scalability

  if (m_out) {
    played = true;
    m_out->update(m_clock.delta_time().count());
    if (m_out->isDone) {
      m_out.reset();
      played = false;
    }
  } else if (m_in) {
    if (m_next) {
      if (m_command == SceneCommand::POP) {
        m_command = SceneCommand::NONE;
        m_scene_list.pop_back();
      } else if (m_command == SceneCommand::CLEAR) {
        m_command = SceneCommand::NONE;
        while (!m_scene_list.empty()) {
          m_scene_list.pop_back();
        }
      }
      m_scene_list.emplace_back(std::move(m_next));
    } else if (m_command == SceneCommand::REMOVE) {
      m_command = SceneCommand::NONE;
      m_scene_list.pop_back();
    }
    m_in->update(m_clock.delta_time().count());
    if (m_in->isDone) {
      m_in.reset();
    }
  }
  audio_manager.update();
}

void Sandtris::draw() {
  Timer t("draw");
  m_window.fill(Color(0, 0, 0));
  m_window_object.fill(Color(0, 0, 0));
  if (!m_scene_list.empty())
    if (m_scene_list.back()) {
      m_scene_list.back()->draw();
    }
  m_window_object.blit(m_window, m_window_draw_offset);
  if (m_out) {
    m_out->draw();
  } else if (m_in) {
    m_in->draw();
  }
}

void Sandtris::run() {
  auto studiosc_anim = std::make_unique<Animation>(*this, 10, true);
  studiosc_anim->load(assets.root / sandtris::assets::kSplashStudioDir);
  studiosc_anim->play();
  auto in = std::make_unique<InFade>();
  std::unique_ptr<Scene> next =
      std::make_unique<StudioSC>(*this, std::move(studiosc_anim), 8);
  add_scene(nullptr, std::move(next), std::move(in));
  bool running = true;
  while (running) {
    m_clock.tick(1e9);
    {
      Timer t("event");
      for (auto &event : sdlgame::event::get()) {
        if (event.type == sdlgame::QUIT or
            (event.type == sdlgame::WINDOWEVENT and
             event["event"] == sdlgame::WINDOWCLOSE)) {
          print_bench_stat();
          running = false;
          break;
        } else if (event.type == sdlgame::WINDOWEVENT) {
          Vector2 res;
          switch (event["event"]) {
          case sdlgame::WINDOWFOCUSGAINED:
          case sdlgame::WINDOWSHOWN:
            m_gameactive = true;
            break;
          case sdlgame::WINDOWFOCUSLOST:
            m_gameactive = false;
            break;
          case sdlgame::WINDOWRESIZED:
          case sdlgame::WINDOWSIZECHANGED:
            res = sdlgame::display::get_window_size();
            if (sdlgame::display::is_fullscreen()) {
              auto pos = sdlgame::display::get_window_pos();
              save_store.save_window_info(pos.first, pos.second, 0, 0);
            } else {
              auto pos = sdlgame::display::get_window_pos();
              save_store.save_window_info(pos.first, pos.second, int(res.x),
                                          int(res.y));
            }
            break;

          case sdlgame::WINDOWMOVED:
            res = sdlgame::display::get_window_size();
            auto pos = sdlgame::display::get_window_pos();
            save_store.save_window_info(pos.first, pos.second, int(res.x),
                                        int(res.y));
            break;
          }
        }
        if (m_gameactive) [[likely]] {
          if (!m_scene_list.empty())
            m_scene_list.back()->handle_event(event);
          audio_manager.handle_event(event);
        }
      }
    }
    if (m_gameactive) [[likely]] {
      update();
      draw();
      sdlgame::display::flip();
      sdlgame::display::set_caption(
          (std::to_string(m_clock.get_fps())).c_str());
    }
  }
}
