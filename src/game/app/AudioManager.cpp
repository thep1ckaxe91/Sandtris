#include "game/app/AudioManager.hpp"
#include "game/app/TetrisEvent.hpp"
#include <sdlgame/music.hpp>

AudioManager::AudioManager(SFX &sfx_ref, SaveStore &save_store)
    : m_save_store(&save_store), sfx(&sfx_ref) {
  sfx_volume = m_save_store->get_sfx_volume();
  music_volume = m_save_store->get_music_volume();
  set_sfx_volume(sfx_volume);
  set_music_volume(music_volume);
}

void AudioManager::handle_event(const sdlgame::event::Event &event) {
  using sandtris::AppEvent;
  using sandtris::to_sdl_event;
  switch (event.type) {
  case to_sdl_event(AppEvent::ButtonClick):
    sfx->button_click.play();
    break;
  case to_sdl_event(AppEvent::ButtonHover):
    sfx->button_hover.play();
    break;
  case to_sdl_event(AppEvent::CountDown):
    sfx->count_down.play();
    break;
  case to_sdl_event(AppEvent::CountDownStart):
    sfx->count_down_start.play();
    break;
  case to_sdl_event(AppEvent::GameOver):
    sfx->game_over.play();
    break;
  case to_sdl_event(AppEvent::Merging):
    sfx->merge.play();
    break;
  case to_sdl_event(AppEvent::Rotate):
    sfx->rotate.play();
    break;
  case to_sdl_event(AppEvent::Scoring):
    sfx->scoring.play();
    break;
  case to_sdl_event(AppEvent::SceneTransIn):
    sfx->transition_in.play();
    break;
  case to_sdl_event(AppEvent::SceneTransOut):
    sfx->transition_out.play();
    break;
  default:
    break;
  }
}

void AudioManager::update() {}

void AudioManager::set_sfx_volume(float value) {
  sfx_volume = value;
  sfx->button_click.set_volume(value);
  sfx->button_hover.set_volume(value);
  sfx->count_down.set_volume(value);
  sfx->count_down_start.set_volume(value);
  sfx->game_over.set_volume(value);
  sfx->merge.set_volume(value);
  sfx->rotate.set_volume(value);
  sfx->scoring.set_volume(value);
  sfx->transition_in.set_volume(value);
  sfx->transition_out.set_volume(value);
  sfx->soft_wind_blow.set_volume(value);
  m_save_store->set_sfx_volume(value);
}

void AudioManager::set_music_volume(float value) {
  music_volume = value;
  sdlgame::music::set_volume(value);
  m_save_store->set_music_volume(value);
}

float AudioManager::get_sfx_volume() {
  sfx_volume = m_save_store->get_sfx_volume();
  return sfx_volume;
}

float AudioManager::get_music_volume() {
  music_volume = m_save_store->get_music_volume();
  return music_volume;
}
