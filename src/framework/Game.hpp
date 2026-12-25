#pragma once
#ifndef GAME_HPP
#define GAME_HPP
#include "game/app/Assets.hpp"
#include "game/app/AudioManager.hpp"
#include "game/app/SaveData.hpp"
#include "framework/Scene.hpp"
#include "framework/SceneTransition.hpp"
#include <SDL_render.h>
#include <filesystem>
#include <memory>
#include <optional>
#include <sdlgame/surface.hpp>
#include <sdlgame/time.hpp>
#include <vector>

/**
 * This class have to be inherit and override

 * This class represent the entire game itself

 * in and out transition memory management is your responsibility
*/
class Game {
protected:
  std::unique_ptr<SceneTransition> m_in;
  std::unique_ptr<SceneTransition> m_out;
  std::unique_ptr<Scene> m_next;
  SceneCommand m_command;
  bool m_gameactive;

public:
  std::vector<std::unique_ptr<Scene>> m_scene_list;
  Assets assets;
  SaveStore save_store;
  Images &images;
  AudioManager audio_manager;
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_TARGET>
      m_window; // window is an actual texture getting drawn on
  sdlgame::surface::Surface<SDL_TEXTUREACCESS_TARGET> &
      m_window_object; // a nullptr texture surface, represent the actual window
  sdlgame::time::Clock m_clock;
  sdlgame::math::Vector2
      m_window_draw_offset; // TODO: this is just a quick patch to be able
                            // to create a screen shake effect, there must
                            // be a cleaner way
  Game(sdlgame::surface::Surface<SDL_TEXTUREACCESS_TARGET> &window_object,
       const std::filesystem::path &asset_root);
  virtual void draw() = 0;
  virtual void update() = 0;
  virtual void run() = 0;
  std::optional<const Scene *const> current_scene() const;
  bool out_transitioning();
  bool in_transitioning();
  void add_scene(std::unique_ptr<SceneTransition> out,
                 std::unique_ptr<Scene> scene,
                 std::unique_ptr<SceneTransition> in);
  // completely goback
  void remove_scene(std::unique_ptr<SceneTransition> out,
                    std::unique_ptr<SceneTransition> in);
  void clear_scene(std::unique_ptr<SceneTransition> out,
                   std::unique_ptr<Scene> scene,
                   std::unique_ptr<SceneTransition> in);
  void pop_scene(std::unique_ptr<SceneTransition> out,
                 std::unique_ptr<Scene> scene,
                 std::unique_ptr<SceneTransition> in);
  virtual ~Game() = default;
};
#endif
