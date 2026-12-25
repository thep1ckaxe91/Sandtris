#pragma once
#ifndef MAINMENU_HPP
#define MAINMENU_HPP
#include "game/ui/CreditButton.hpp"
#include "game/ui/HTPButton.hpp"
#include "game/ui/OptionButton.hpp"
#include "game/ui/PBButton.hpp"
#include "game/ui/QuitButton.hpp"
#include "game/ui/ResumeButton.hpp"
#include "framework/Scene.hpp"
#include "game/ui/StartButton.hpp"
#include <memory>

class MainMenu : public Scene {
  std::shared_ptr<StartButton> start_button;
  std::shared_ptr<QuitButton> quit_button;
  std::shared_ptr<CreditButton> credit_button;
  std::shared_ptr<PBButton> pb_button;
  std::shared_ptr<HTPButton> htp_button;
  std::shared_ptr<OptionButton> option_button;
  std::shared_ptr<ResumeButton> resume_button;

  bool can_resume;
public:
  MainMenu(Game &game);
  void handle_event(const sdlgame::event::Event &event);
  void update();
  void draw();
  ~MainMenu();
};

#endif
