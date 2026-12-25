#pragma once
#ifndef SPLASH_SCREENS_HPP
#define SPLASH_SCREENS_HPP

#include "framework/SplashScreen.hpp"
#include <memory>
// FIXME: shoudn't these Animation param be hold by std::unique_ptr instead?
class StudioSC : public SplashScreen {
public:
  StudioSC(Game &gameInstance, std::unique_ptr<Animation> anim,
           double duration = 3);
  void handle_event(const sdlgame::event::Event &event) override;
  void update() override;
  void on_finish() override;
};

class SDLSC : public SplashScreen {
public:
  SDLSC(Game &gameInstance, std::unique_ptr<Animation> anim,
        double duration = 2);
  void handle_event(const sdlgame::event::Event &event) override;
  void update() override;
  void on_finish() override;
};

#endif
