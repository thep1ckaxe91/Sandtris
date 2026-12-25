#pragma once
#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include "game/app/SFX.hpp"
#include "game/app/SaveData.hpp"
#include <sdlgame/event.hpp>

class AudioManager {
private:
  float sfx_volume = 1.0f;
  float music_volume = 1.0f;
  SaveStore *m_save_store = nullptr;

public:
  SFX *sfx = nullptr;
  AudioManager() = default;
  AudioManager(SFX &sfx_ref, SaveStore &save_store);
  void update();
  void handle_event(const sdlgame::event::Event &event);
  void set_sfx_volume(float value);
  float get_sfx_volume();
  void set_music_volume(float value);
  float get_music_volume();
};

#endif
